import { api, notifyChanged } from './client'
export const exchangesApi = {
  create: (body) => api.post('/api/exchange-requests', body).then((r) => { notifyChanged(); return r.data }),
  incoming: () => api.get('/api/exchange-requests/incoming').then((r) => r.data),
  outgoing: () => api.get('/api/exchange-requests/outgoing').then((r) => r.data),
  transition: (id, action) => api.patch(`/api/exchange-requests/${id}/${action}`).then((r) => { notifyChanged(); return r.data }),
  adminList: (status) => api.get('/api/admin/exchange-requests', { params: status ? { status } : {} }).then((r) => r.data),
}
