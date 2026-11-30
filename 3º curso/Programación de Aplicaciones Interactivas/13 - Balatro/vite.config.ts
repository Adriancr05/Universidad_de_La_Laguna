import { defineConfig } from 'vite';

export default defineConfig({
  base: '/25-26-pai-p13-balatro-Adriancr05/',
  server: {
    open: 'index.html',
  },
  build: {
    outDir: 'dist',
    emptyOutDir: true,
    rollupOptions: {
      input: {
        index: './index.html',
        balatro: './src/balatro.html',
        uml: './src/uml/uml.html',
      },
    },
  },
});
