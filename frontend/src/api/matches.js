import { api } from './client'
export const matchesApi = {
  list: (strategy = 'mutual') => api.get('/api/matches', { params: { strategy } }).then((r) => r.data),
  get: (userId, strategy = 'mutual') => api.get(`/api/matches/${userId}`, { params: { strategy } }).then((r) => r.data),
}
