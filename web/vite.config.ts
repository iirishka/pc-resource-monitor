import { defineConfig } from "vite";

export default defineConfig({
    base: "./",
    build: {
        outDir: "../res/web",
        emptyOutDir: true
    },
    server: {
        proxy: {
            "/api": "http://localhost:8080"
        }
    }
});