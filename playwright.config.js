// ju -- 2026 -- playwright.config.js
// Dieselben Tests laufen lokal, im Pages-Unterordner oder gegen die öffentliche URL.
import { defineConfig, devices } from "@playwright/test";

const preview = process.env.PAGES_PREVIEW === "1";
const localURL = "http://127.0.0.1:38246/" + (preview ? "c_algorithmen/" : "");
const publicURL = process.env.PLAYER_URL;

export default defineConfig({
  testDir: "tests/e2e",
  timeout: publicURL ? 120000 : 60000,
  reporter: "list",
  use: {
    baseURL: publicURL || localURL,
    headless: true,
  },
  projects: [{ name: "chromium", use: { ...devices["Desktop Chrome"] } }],
  webServer: publicURL ? undefined : {
    command: "python3 -m http.server 38246 --bind 127.0.0.1 --directory " + (preview ? "build/pages" : "web"),
    url: localURL,
    reuseExistingServer: false,
    timeout: 30000,
  },
});
