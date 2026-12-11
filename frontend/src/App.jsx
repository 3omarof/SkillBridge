import { BrowserRouter, Link, Navigate, Route, Routes } from 'react-router-dom'
import { AdminRoute, GuestOnly, ProtectedRoute } from './components/RouteGuards'
import { AuthProvider } from './context/AuthContext'
import { LoginPage, RegisterPage } from './pages/AuthPages'
import { AppLayout } from './components/Navigation'
import { ToastProvider } from './components/ui'
import { LandingPage, DashboardPage, ProfilePage, BrowseUsersPage, UserDetailsPage } from './pages/ContentPages'
import { ExchangesPage, SessionsPage, NotificationsPage } from './pages/WorkflowPages'
import { AdminPage } from './pages/AdminPage'

function RoutesView() { return <Routes><Route path="/" element={<LandingPage />} /><Route element={<GuestOnly />}><Route path="/login" element={<LoginPage />} /><Route path="/register" element={<RegisterPage />} /></Route><Route element={<ProtectedRoute />}><Route element={<AppLayout />}><Route path="/dashboard" element={<DashboardPage />} /><Route path="/profile" element={<ProfilePage />} /><Route path="/users" element={<BrowseUsersPage />} /><Route path="/users/:id" element={<UserDetailsPage />} /><Route path="/exchanges" element={<ExchangesPage />} /><Route path="/sessions" element={<SessionsPage />} /><Route path="/notifications" element={<NotificationsPage />} /><Route element={<AdminRoute />}><Route path="/admin" element={<AdminPage />} /></Route></Route></Route><Route path="*" element={<Navigate to="/" replace />} /></Routes> }
export default function App() { return <BrowserRouter><AuthProvider><ToastProvider><RoutesView /></ToastProvider></AuthProvider></BrowserRouter> }
