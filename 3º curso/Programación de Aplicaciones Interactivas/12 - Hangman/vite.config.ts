import { defineConfig } from 'vite';

export default defineConfig({
  base: './',
  server: {
    open: 'index.html',
  },
  build: {
    outDir: 'dist',
    emptyOutDir: true,
    rollupOptions: {
      input: {
        index: './index.html',
        hangman: './src/hangman.html',
        uml: './src/uml/uml.html',
      }
    }
  }
});
