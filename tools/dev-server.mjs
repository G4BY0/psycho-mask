// Zero-dependency dev server for the UI.
//   node tools/dev-server.mjs [port]
// Serves data/ just like the ESP8266 would. Since /api/* doesn't exist here,
// the page detects there's no mask and starts in DEMO MODE.
import { createServer } from "node:http";
import { readFile } from "node:fs/promises";
import { extname, join, normalize, dirname } from "node:path";
import { fileURLToPath } from "node:url";

const root = join(dirname(fileURLToPath(import.meta.url)), "..", "data");
const port = Number(process.argv[2] || process.env.PORT || 8787);
const types = {
  ".html": "text/html; charset=utf-8", ".css": "text/css", ".js": "application/javascript",
  ".svg": "image/svg+xml", ".png": "image/png", ".webp": "image/webp", ".json": "application/json",
};

createServer(async (req, res) => {
  let path = decodeURIComponent(new URL(req.url, "http://x").pathname);
  if (path.endsWith("/")) path += "index.html";
  const file = normalize(join(root, path));
  if (!file.startsWith(root) || path.startsWith("/api/")) {
    res.writeHead(404, { "Content-Type": "application/json" }).end('{"error":"no mask"}');
    return;
  }
  try {
    const body = await readFile(file);
    res.writeHead(200, { "Content-Type": types[extname(file)] || "application/octet-stream", "Cache-Control": "no-store" }).end(body);
  } catch {
    res.writeHead(404).end("404");
  }
}).listen(port, () => console.log(`PSYCHO MASK UI → http://localhost:${port}`));
