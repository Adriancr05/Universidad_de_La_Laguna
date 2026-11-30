import { defineConfig } from 'vite';

export default defineConfig({
  base: '/25-26-pai-p14-trapezoidalrule-Adriancr05/',
  server: {
    open: 'index.html',
  },
  build: {
    outDir: 'dist',
    emptyOutDir: true,
    rollupOptions: {
      input: {
        index: './index.html',
        integral: './src/integral.html',
        uml: './src/uml/uml.html',
      },
    },
  },
});
