import { api } from './client'
export const reviewsApi = { create: (body) => api.post('/api/reviews', body).then((r) => r.data) }
