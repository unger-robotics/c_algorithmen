// ju -- 2026 -- player.spec.js
// Smoke-Test des Web-Players: jeden Algorithmus aus dem Manifest laden, bis ans
// Ende abspielen (alle Events durch den Renderer schicken) und sicherstellen,
// dass kein Renderer fehlt und keine JS-Konsolen-/Laufzeitfehler auftreten.
import { readFile } from "node:fs/promises";
import { test, expect } from "@playwright/test";

test("Player spielt jeden Algorithmus fehlerfrei bis zum Ende ab", async ({ page }) => {
  const errors = [];
  page.on("console", (m) => { if (m.type() === "error") errors.push(m.text()); });
  page.on("pageerror", (e) => errors.push(String(e)));

  await page.goto("./");
  // Erst nach dem ersten Trace wechseln, damit der Standardaufruf auf Pages
  // nicht mit dem nächsten Laden desselben Beispiels konkurriert.
  await expect(page.locator("#meta")).not.toBeEmpty();

  const select = page.locator("#algo");
  // Manifest geladen -> Dropdown gefüllt
  await expect.poll(async () => await select.locator("option").count())
    .toBeGreaterThan(0);

  const values = await select.locator("option")
    .evaluateAll((opts) => opts.map((o) => o.value));

  for (const v of values) {
    // Auswahl setzen und sicher den Trace-Fetch abwarten
    const [resp] = await Promise.all([
      page.waitForResponse((r) => r.url().includes("traces/" + v) && r.request().method() === "GET"),
      select.selectOption(v),
    ]);
    expect(resp.ok(), `Trace ${v} lädt nicht (HTTP ${resp.status()})`).toBeTruthy();

    const trace = await resp.json();
    await expect(page.locator("#meta")).toContainText(trace.titel);

    // Renderer muss existieren (Status meldet sonst "Kein Renderer für view=…")
    await expect(page.locator("#status")).not.toContainText("Kein Renderer");

    // bis ans Ende springen: Timeline auf Maximum -> Renderer wendet alle Events an
    const total = trace.events.length;
    await expect(page.locator("#total")).toHaveText(String(total));
    expect(total, `Trace ${v} hat keine Events`).toBeGreaterThan(0);
    await page.locator("#timeline").evaluate((el, t) => {
      el.value = String(t);
      el.dispatchEvent(new Event("input"));
    }, total);
    await expect(page.locator("#step")).toHaveText(String(total));
  }

  expect(errors, "JS-Fehler im Player:\n" + errors.join("\n")).toEqual([]);
});

test("CAN-01 zeigt beide Grenzen, Restdaten und den variablen Wunsch", async ({ page }) => {
  await page.goto("./?demo=can01_demo");
  for (const [id, expected] of [["T02", 50], ["T03", 0], ["Z01", 50], ["Z02", 50], ["T06", 0], ["Z03", 0], ["T08", 37]]) {
    await page.getByRole("button", { name: id, exact: true }).click();
    await expect(page.locator("#sample-id")).toHaveText(id);
    await expect(page.locator("#command")).toHaveText(expected + " %");
    if (id === "Z03") await expect(page.locator("#raw-hint")).toBeVisible();
  }
  await page.locator("#fwd").click();
  await expect(page.locator("#status")).toContainText("37 %");
  await page.locator("#reset").click();
  await expect(page.locator("#command")).toHaveText("–");
  await page.getByRole("button", { name: "T06", exact: true }).click();
  await expect(page.locator("#age")).toHaveText("50 ms");
  await expect(page.locator("#sample-reason")).toContainText("Datenalter");
});

test("AMR schaltet zwischen Normalweg, Umweg und unerreichbarem Ziel um", async ({ page }) => {
  await page.goto("./?demo=amr_route_demo");
  await expect(page.locator("#status")).toContainText("Weg A-C-D-F · Kosten 7");
  await page.getByRole("button", { name: "D–F gesperrt" }).click();
  await expect(page.locator("#status")).toContainText("Weg A-C-F · Kosten 10");
  await page.getByRole("button", { name: "Ziel F abgetrennt" }).click();
  await page.locator("#fwd").click();
  await expect(page.locator("#status")).toContainText("Ziel unerreichbar");
  await page.getByRole("button", { name: "Alle Gänge frei" }).click();
  await expect(page.locator("#status")).toContainText("Kosten 7");
});

test("CAN-01 und AMR passen auf schmale Displays", async ({ page }) => {
  for (const width of [320, 390]) {
    await page.setViewportSize({ width, height: 844 });
    for (const demo of ["amr_route_demo", "can01_demo"]) {
      await page.goto("./?demo=" + demo);
      await expect(page.locator("#cases button[aria-pressed=true]")).toBeVisible();
      expect(await page.evaluate(() => globalThis.document.documentElement.scrollWidth)).toBeLessThanOrEqual(width);
    }
  }
});

test("Beide Websites verweisen auf Projektkarte, Lernpfad und Quellcode", async ({ page }) => {
  await page.goto("./?demo=can01_demo");
  const project = page.getByRole("navigation", { name: "Zum Projekt" });
  const repo = "https://github.com/unger-robotics/c_algorithmen";
  await expect(project.getByRole("link", { name: "Messlabor" }))
    .toHaveAttribute("href", "https://www.messlabor.cloud/#c-algorithmen");
  await expect(project.getByRole("link", { name: "Lernpfad" }))
    .toHaveAttribute("href", repo + "/blob/main/docs/lernpfad.md");
  await expect(project.getByRole("link", { name: "Quellcode auf GitHub" })).toHaveAttribute("href", repo);
  await expect(page.locator('link[rel="canonical"]')).toHaveAttribute("href", "https://www.messlabor.cloud/c-algorithmen/");
});

test("Beide Handbücher lassen sich als vollständige PDFs herunterladen", async ({ page }) => {
  await page.goto("./?demo=can01_demo");
  for (const name of ["Anwenderhandbuch", "Entwicklerhandbuch"]) {
    const file = name.toLowerCase() + ".pdf";
    const link = page.getByRole("link", { name: name + " (PDF)", exact: true });
    await expect(link).toHaveAttribute("href", "pdf/" + file);
    await expect(link).toHaveAttribute("type", "application/pdf");
    const [download] = await Promise.all([page.waitForEvent("download"), link.click()]);
    expect(download.suggestedFilename()).toBe("c-algorithmen-" + file);
    const expected = await readFile(new URL("../../web/pdf/" + file, import.meta.url));
    const actual = await readFile(await download.path());
    expect(actual.subarray(0, 5).toString()).toBe("%PDF-");
    expect(actual.equals(expected), file + " weicht vom geprüften PDF ab").toBe(true);
  }
});
