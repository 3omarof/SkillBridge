import React from 'react'
import { createRoot } from 'react-dom/client'
import './styles.css'

function Bootstrap() {
  return <main className="min-h-screen bg-navy text-white grid place-items-center"><h1 className="text-3xl font-bold">SkillBridge</h1></main>
}

createRoot(document.getElementById('root')).render(<React.StrictMode><Bootstrap /></React.StrictMode>)
