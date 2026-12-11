import { api, notifyChanged } from './client'
export const sessionsApi = {
  list: (scope) => api.get('/api/sessions', { params: { scope } }).then((r) => r.data),
  get: (id) => api.get(`/api/sessions/${id}`).then((r) => r.data),
  create: (body) => api.post('/api/sessions', body).then((r) => { notifyChanged(); return r.data }),
  update: (id, body) => api.put(`/api/sessions/${id}`, body).then((r) => { notifyChanged(); return r.data }),
  updateStatus: (id, status) => api.patch(`/api/sessions/${id}/status`, { status }).then((r) => { notifyChanged(); return r.data }),
}
