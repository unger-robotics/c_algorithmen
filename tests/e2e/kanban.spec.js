// ju -- 2026 -- kanban.spec.js
// Das Board läuft eigenständig als lokale Datei, mit einem leeren Testprofil pro Fall.
import { execFileSync } from "node:child_process";
import { resolve } from "node:path";
import { pathToFileURL } from "node:url";
import { test, expect } from "@playwright/test";

const boardURL = pathToFileURL(resolve("kanban_board.html")).href;
const key = "kanban_c_algorithmen";

async function readState(page) {
  return page.evaluate(k => JSON.parse(globalThis.localStorage.getItem(k)), key);
}

async function startWith(page, data) {
  await page.evaluate(([k, value]) => globalThis.localStorage.setItem(k, JSON.stringify(value)), [key, data]);
  await page.reload();
}

test("Board deckt die Quelldateien ab und speichert Fortschritt pro Fachthema", async ({ page }) => {
  await page.goto(boardURL);
  const files = execFileSync("git", ["ls-files", "src", "lib", "tests/unit"], { encoding: "utf8" })
    .split("\n").filter(f => /\.(c|cpp|h)$/.test(f)).sort();
  const cards = page.locator("#board .card");
  expect((await cards.locator(".path").allTextContents()).sort()).toEqual(files);
  for (const [topic, demo] of [["AMR-Routen", "amr_route_demo"], ["CAN-01", "can01_demo"]]) {
    const button = page.locator('[data-focus="' + topic + '"]');
    const links = page.locator(".topic-actions").filter({ has: button });
    await expect(links.getByRole("link", { name: /Online/ }))
      .toHaveAttribute("href", "https://unger-robotics.github.io/c_algorithmen/?demo=" + demo);
    await expect(links.getByRole("link", { name: /Lokal/ }))
      .toHaveAttribute("href", "http://127.0.0.1:8000/?demo=" + demo);
    await button.click();
    await expect(cards).toHaveCount(4);
    await expect(cards.locator(".exercise")).toHaveCount(4);
    await expect(page.locator('#filter [aria-pressed=true]')).toHaveText(topic);
  }
  const card = page.locator('.card[data-id="lib/can01.c"]');
  await card.locator("textarea").fill("Grenze von 50 ms nachgerechnet");
  for (const check of ["gelesen", "verstanden", "nachgebaut", "test"]) {
    await card.locator('[data-check="' + check + '"]').check();
  }
  await page.reload();
  await expect(card).toHaveAttribute("data-status", "verstanden");
  await expect(card.locator("textarea")).toHaveValue("Grenze von 50 ms nachgerechnet");
  await expect(page.locator("#progcount")).toHaveText("1 / " + files.length + " verstanden");
  await page.setViewportSize({ width: 390, height: 844 });
  expect(await page.evaluate(() => globalThis.document.documentElement.scrollWidth)).toBeLessThanOrEqual(390);
});

test("Version 1 wird beim Start und beim Import einmalig und verlustfrei ergänzt", async ({ page }) => {
  await page.goto(boardURL);
  const current = await readState(page);
  const original = current.cards.filter(c => !["CAN-01", "AMR-Routen"].includes(c.kategorie)
    && !c.id.endsWith(".cpp") && c.id !== "src/grundlagen/eingabe.h");
  expect(original).toHaveLength(50);
  const deleted = original.shift();
  const working = original.find(c => c.id.endsWith("/dijkstra.c"));
  working.status = "arbeit";
  working.checks.gelesen = true;
  working.notiz = "Pfad A < C und D prüfen";
  original.push({ ...working, id: "custom-1", titel: "Eigene Aufgabe", pfad: "" });
  const old = {
    version: 1, cards: original,
    smart: [{ id: "g1", titel: "Mein Ziel", s: "Wegkosten berechnen" }],
    todos: [{ id: "t1", text: "Graph zeichnen", done: true }],
    roadmap: { Graphen: { notiz: "Dijkstra zuerst", ziel: "2027-01-15" } },
    ui: { tab: "board", filter: "Graphen" },
  };
  await startWith(page, old);
  const migrated = await readState(page);
  expect(migrated).toEqual({ ...old, version: 2, cards: expect.arrayContaining(old.cards) });
  const ids = migrated.cards.map(c => c.id);
  expect(ids).not.toContain(deleted.id);
  expect(ids).toHaveLength(old.cards.length + 11);
  expect(new Set(ids).size).toBe(ids.length);
  await page.reload();
  expect(await readState(page)).toEqual(migrated);

  page.on("dialog", dialog => dialog.accept());
  await page.locator('[data-focus="CAN-01"]').click();
  await page.locator('[data-del="lib/can01.c"]').click();
  await page.reload();
  await expect(page.locator("#board .card")).toHaveCount(3);
  await page.locator("#file-import").setInputFiles({
    name: "stand-v1.json", mimeType: "application/json", buffer: Buffer.from(JSON.stringify(old)),
  });
  await expect.poll(() => readState(page)).toEqual(migrated);
  await expect(page.locator('.card[data-id="custom-1"] textarea')).toHaveValue(working.notiz);
});

test("Unbekannte neuere Version wird beim Öffnen nicht überschrieben", async ({ page }) => {
  await page.goto(boardURL);
  const future = { version: 99, cards: [], extra: "unverändert" };
  await startWith(page, future);
  await expect(page.locator("#storage-hint")).toBeVisible();
  expect(await readState(page)).toEqual(future);
});

test("Ein beschädigter Import lässt den aktuellen Lernstand unverändert", async ({ page }) => {
  await page.goto(boardURL);
  await page.locator('[data-focus="AMR-Routen"]').click();
  const original = await readState(page);
  const alert = page.waitForEvent("dialog");
  await page.locator("#file-import").setInputFiles({
    name: "defekt.json", mimeType: "application/json",
    buffer: Buffer.from(JSON.stringify({ version: 2, cards: [], todos: [null] })),
  });
  const dialog = await alert;
  const type = dialog.type();
  await dialog.dismiss();
  expect(type).toBe("alert");
  expect(await readState(page)).toEqual(original);
});
