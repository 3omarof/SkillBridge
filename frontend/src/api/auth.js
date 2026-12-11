import { api } from './client'
export const authApi = {
  login: (body) => api.post('/api/auth/login', body).then((r) => r.data),
  register: (body) => api.post('/api/auth/register', body).then((r) => r.data),
}
