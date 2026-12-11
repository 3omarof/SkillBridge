import { api } from './client'
export const reportsApi = {
  create: (body) => api.post('/api/reports', body).then((r) => r.data),
  list: (status) => api.get('/api/admin/reports', { params: status ? { status } : {} }).then((r) => r.data),
  update: (id, body) => api.patch(`/api/admin/reports/${id}`, body),
}
