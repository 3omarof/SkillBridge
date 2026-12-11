import { api, notifyChanged } from './client'
export const reviewsApi = { create: (body) => api.post('/api/reviews', body).then((r) => { notifyChanged(); return r.data }) }
