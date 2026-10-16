import { defineConfig } from 'vite'
import tailwindcss from '@tailwindcss/vite'

export default defineConfig({
  plugins: [
    tailwindcss(),
  ],
  root: './src/web',
  build: {
    outDir: '../../data',
    emptyOutDir: true,
  }
})
