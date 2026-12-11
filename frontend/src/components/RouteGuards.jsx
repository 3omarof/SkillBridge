import { Navigate, Outlet, useLocation } from 'react-router-dom'
import { useAuth } from '../context/AuthContext'

export function ProtectedRoute() {
  const { token, currentUser, loading } = useAuth()
  const location = useLocation()
  if (loading) return <div className="grid min-h-screen place-items-center">Loading your account…</div>
  if (!token || !currentUser) return <Navigate to="/login" replace state={{ from: location.pathname }} />
  return <Outlet />
}

export function AdminRoute() {
  const { role } = useAuth()
  return role === 'admin' ? <Outlet /> : <Navigate to="/dashboard" replace />
}

export function GuestOnly({ children }) {
  const { token, currentUser, loading } = useAuth()
  if (loading) return <div className="grid min-h-screen place-items-center">Loading your account…</div>
  return token && currentUser ? <Navigate to="/dashboard" replace /> : children || <Outlet />
}
