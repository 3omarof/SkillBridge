import { useCallback, useMemo, useState } from 'react'
import { useNavigate, useSearchParams } from 'react-router-dom'
import { exchangesApi } from '../api/exchanges'
import { extractApiError } from '../api/errors'
import { matchesApi } from '../api/matches'
import { notificationsApi } from '../api/notifications'
import { reviewsApi } from '../api/reviews'
import { sessionsApi } from '../api/sessions'
import { usersApi } from '../api/users'
import { useAuth } from '../context/AuthContext'
import { useRemote } from '../hooks/useRemote'
import { Badge, Button, Card, ConfirmDialog, EmptyState, ErrorMessage, Input, Modal, Pagination, Select, Spinner, StarRating, Textarea, useToast } from '../components/ui'

function Title({ title, description, eyebrow = 'Your learning space' }) { return <div className="mb-7"><p className="text-sm font-semibold text-accent">{eyebrow}</p><h1 className="mt-1 text-3xl font-bold text-navy">{title}</h1>{description && <p className="mt-2 text-slate-500">{description}</p>}</div> }
function LoadState({ loading, error, refresh, children }) { if (loading) return <div className="grid min-h-40 place-items-center"><Spinner /></div>; if (error) return <ErrorMessage error={error} onRetry={refresh} />; return children }
const counterpartId = (request, userId) => Number(request.sender_id) === Number(userId) ? request.receiver_id : request.sender_id

export function ExchangesPage() {
  const { currentUser } = useAuth(); const toast = useToast()
  const [search, setSearch] = useSearchParams(); const tab = search.get('tab') === 'outgoing' ? 'outgoing' : 'incoming'
  const request = useCallback(async () => {
    const [incoming, outgoing] = await Promise.all([exchangesApi.incoming(), exchangesApi.outgoing()])
    const completed = [...incoming, ...outgoing].filter((item) => item.status === 'Completed')
    const reviews = await Promise.all(completed.map((item) => usersApi.reviews(counterpartId(item, currentUser.id)).catch(() => [])))
    const reviewed = new Set()
    completed.forEach((item, index) => { if (reviews[index].some((review) => Number(review.reviewer_id) === Number(currentUser.id) && Number(review.exchange_request_id) === Number(item.id))) reviewed.add(item.id) })
    return { incoming, outgoing, reviewed }
  }, [currentUser.id])
  const { data, loading, error, refresh } = useRemote(request)
  const [confirm, setConfirm] = useState(null); const [review, setReview] = useState(null); const [rating, setRating] = useState(5); const [comment, setComment] = useState('')
  const items = data?.[tab] || []
  async function transition(item, action) { try { await exchangesApi.transition(item.id, action); const statusText = { accept: 'accepted', reject: 'rejected', cancel: 'canceled', complete: 'completed' }[action]; toast(`Request ${statusText}`); setConfirm(null); refresh() } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  async function submitReview(event) { event.preventDefault(); try { await reviewsApi.create({ exchange_request_id: review.id, rating, comment }); toast('Review submitted'); setReview(null); setRating(5); setComment(''); refresh() } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  return <><Title title="Exchange requests" description="Manage your incoming and outgoing skill exchanges." /><div className="mb-5 inline-flex rounded-xl bg-slate-100 p-1" role="tablist" aria-label="Exchange request direction">{[['incoming','Incoming'],['outgoing','Outgoing']].map(([value,label]) => <button key={value} role="tab" aria-selected={tab === value} className={`rounded-lg px-4 py-2 text-sm font-semibold ${tab === value ? 'bg-white text-accent shadow-sm' : 'text-slate-600'}`} onClick={() => setSearch(value === 'incoming' ? {} : { tab: value })}>{label}</button>)}</div><LoadState loading={loading} error={error} refresh={refresh}>{items.length ? <div className="space-y-3">{items.map((item) => <Card key={item.id} className="flex flex-wrap items-center justify-between gap-4"><div className="min-w-56 flex-1"><div className="flex items-center gap-3"><h2 className="font-bold text-navy">Request #{item.id}</h2><Badge>{item.status}</Badge></div><p className="mt-2 text-sm text-slate-600">{item.message || 'No message was included.'}</p><p className="mt-1 text-xs text-slate-400">{tab === 'incoming' ? `From member #${item.sender_id}` : `To member #${item.receiver_id}`}</p></div><div className="flex flex-wrap items-center gap-2">{(item.allowedActions || []).map((action) => <Button key={action} variant={['reject','cancel'].includes(action) ? 'danger' : 'primary'} onClick={() => ['reject','cancel'].includes(action) ? setConfirm({ item, action }) : transition(item, action)}>{action[0].toUpperCase() + action.slice(1)}</Button>)}{item.status === 'Completed' && !data.reviewed.has(item.id) && <Button variant="secondary" onClick={() => setReview(item)}>Leave a review</Button>}{item.status === 'Completed' && data.reviewed.has(item.id) && <span className="text-sm text-emerald-700">Review submitted</span>}</div></Card>)}</div> : <EmptyState title={`No ${tab} requests`} description="When a member starts an exchange with you, it will appear here." />}</LoadState><ConfirmDialog open={Boolean(confirm)} title={`${confirm?.action === 'cancel' ? 'Cancel' : 'Reject'} this request?`} description="This will update the exchange status and notify the other participant." confirmLabel={confirm?.action === 'cancel' ? 'Cancel request' : 'Reject request'} onCancel={() => setConfirm(null)} onConfirm={() => transition(confirm.item, confirm.action)} /><Modal open={Boolean(review)} title="Leave a review" onClose={() => setReview(null)} footer={<><Button variant="secondary" onClick={() => setReview(null)}>Cancel</Button><Button form="review-form">Submit review</Button></>}><form id="review-form" onSubmit={submitReview} className="space-y-4"><StarRating value={rating} onChange={setRating} /><Textarea label="Your review" rows={4} value={comment} onChange={(e) => setComment(e.target.value)} maxLength={1000} /></form></Modal></>
}

export function SessionsPage() {
  const { currentUser } = useAuth(); const toast = useToast()
  const [tab, setTab] = useState('upcoming')
  const request = useCallback(async () => {
    const [upcoming, history, incoming, outgoing, ownSkills] = await Promise.all([sessionsApi.list('upcoming'), sessionsApi.list('history'), exchangesApi.incoming(), exchangesApi.outgoing(), usersApi.skills()])
    const accepted = [...incoming, ...outgoing].filter((item) => item.status === 'Accepted')
    const [details, partners] = await Promise.all([
      Promise.all(accepted.map((item) => matchesApi.get(counterpartId(item, currentUser.id)).catch(() => null))),
      Promise.all(accepted.map((item) => usersApi.get(counterpartId(item, currentUser.id)).catch(() => null))),
    ])
    return { upcoming, history, accepted, ownSkills, details, partners }
  }, [currentUser.id])
  const { data, loading, error, refresh } = useRemote(request)
  const [form, setForm] = useState({ exchange_request_id: '', skill_id: '', teacher_id: '', scheduled_local: '', duration_minutes: 60, details: '' })
  const [confirm, setConfirm] = useState(null)
  const items = data?.[tab] || []
  const teacherSkills = useMemo(() => {
    if (!form.exchange_request_id || !form.teacher_id || !data) return []
    const index = data.accepted.findIndex((item) => String(item.id) === form.exchange_request_id)
    if (index < 0) return []
    const match = data.details[index]
    const selfTeaches = Number(form.teacher_id) === Number(currentUser.id)
    if (match) {
      const matchedSkills = selfTeaches ? match.canTeach : match.canLearn
      if (matchedSkills?.length) return matchedSkills
    }
    if (selfTeaches) return (data.ownSkills?.offered || []).map((s) => ({ id: s.skillId, name: s.name }))
    return (data.partners?.[index]?.offeredSkills || []).map((s) => ({ id: s.skillId, name: s.name }))
  }, [form.exchange_request_id, form.teacher_id, data, currentUser.id])
  async function createSession(event) { event.preventDefault(); try { const local = new Date(form.scheduled_local); await sessionsApi.create({ exchange_request_id: Number(form.exchange_request_id), skill_id: Number(form.skill_id), teacher_id: Number(form.teacher_id), learner_id: Number(form.teacher_id) === Number(currentUser.id) ? counterpartId(data.accepted.find((item) => String(item.id) === form.exchange_request_id), currentUser.id) : currentUser.id, scheduled_at: local.toISOString(), duration_minutes: Number(form.duration_minutes), details: form.details }); toast('Session scheduled'); setForm({ exchange_request_id: '', skill_id: '', teacher_id: '', scheduled_local: '', duration_minutes: 60, details: '' }); refresh() } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  async function changeStatus(session, status) { try { await sessionsApi.updateStatus(session.id, status); toast(`Session marked ${status.replace(/([a-z])([A-Z])/g, '$1 $2').toLowerCase()}`); setConfirm(null); refresh() } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  return <><Title title="Learning sessions" description="Schedule time together and follow each session through completion." /><LoadState loading={loading} error={error} refresh={refresh}><Card className="mb-6"><h2 className="text-xl font-bold text-navy">Schedule a session</h2>{data?.accepted?.length ? <form className="mt-4 grid gap-4 md:grid-cols-2 xl:grid-cols-3" onSubmit={createSession}><Select label="Accepted exchange" value={form.exchange_request_id} onChange={(e) => setForm({ ...form, exchange_request_id: e.target.value, skill_id: '', teacher_id: '' })} required><option value="">Choose exchange</option>{(data?.accepted || []).map((item) => <option key={item.id} value={item.id}>Request #{item.id} · member #{counterpartId(item,currentUser.id)}</option>)}</Select><Select label="Teacher" value={form.teacher_id} onChange={(e) => setForm({ ...form, teacher_id: e.target.value, skill_id: '' })} required><option value="">Choose teacher</option>{form.exchange_request_id && <><option value={currentUser.id}>Me</option><option value={counterpartId(data.accepted.find((item) => String(item.id) === form.exchange_request_id),currentUser.id)}>Exchange partner</option></>}</Select><Select label="Skill" value={form.skill_id} onChange={(e) => setForm({ ...form, skill_id: e.target.value })} required><option value="">Choose skill</option>{teacherSkills.map((skill) => <option key={skill.id} value={skill.id}>{skill.name}</option>)}</Select><Input label="Date and time" type="datetime-local" value={form.scheduled_local} onChange={(e) => setForm({ ...form, scheduled_local: e.target.value })} required /><Input label="Duration (minutes)" type="number" min="15" max="480" value={form.duration_minutes} onChange={(e) => setForm({ ...form, duration_minutes: e.target.value })} required /><Input label="Details" value={form.details} onChange={(e) => setForm({ ...form, details: e.target.value })} /><div className="md:col-span-2 xl:col-span-3"><Button>Schedule session</Button></div></form> : <p className="mt-3 text-sm text-slate-500">Accept an exchange request before scheduling a session.</p>}</Card><div className="mb-4 inline-flex rounded-xl bg-slate-100 p-1" role="tablist" aria-label="Session list">{[['upcoming','Upcoming'],['history','History']].map(([value,label]) => <button key={value} role="tab" aria-selected={tab===value} onClick={() => setTab(value)} className={`rounded-lg px-4 py-2 text-sm font-semibold ${tab===value?'bg-white text-accent shadow-sm':'text-slate-600'}`}>{label}</button>)}</div>{items.length ? <div className="space-y-3">{items.map((session) => <Card key={session.id} className="flex flex-wrap items-center justify-between gap-4"><div><div className="flex items-center gap-3"><h3 className="font-bold text-navy">Session #{session.id}</h3><Badge>{session.status}</Badge></div><p className="mt-1 text-sm text-slate-600">{new Date(session.scheduled_at).toLocaleString()} · {session.duration_minutes} minutes</p><p className="mt-1 text-sm text-slate-500">{session.details}</p></div><div className="flex gap-2">{(session.allowedStatusTransitions || []).map((next) => <Button key={next} variant={next === 'Cancelled' ? 'danger' : 'secondary'} onClick={() => next === 'Cancelled' ? setConfirm({ session, status: next }) : changeStatus(session, next)}>{next === 'InProgress' ? 'Start session' : next}</Button>)}</div></Card>)}</div> : <EmptyState title={tab === 'upcoming' ? 'No upcoming sessions' : 'No session history'} description="Your scheduled sessions will appear here." />}</LoadState><ConfirmDialog open={Boolean(confirm)} title="Cancel this session?" description="The other participant will be notified." confirmLabel="Cancel session" onCancel={() => setConfirm(null)} onConfirm={() => changeStatus(confirm.session, confirm.status)} /></>
}

export function NotificationsPage() {
  const { currentUser } = useAuth(); const navigate = useNavigate(); const [page, setPage] = useState(1); const toast = useToast()
  const request = useCallback(() => notificationsApi.list(page, 20), [page])
  const { data, loading, error, refresh } = useRemote(request)
  async function markAll() { try { await notificationsApi.markAllRead(); toast('All notifications marked as read'); refresh() } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  async function open(item) { try { if (!item.is_read) await notificationsApi.markRead(item.id); refresh(); const routes = { RequestCreated:'/exchanges', RequestAccepted:'/exchanges', RequestRejected:'/exchanges', RequestCancelled:'/exchanges', RequestCompleted:'/exchanges', SessionScheduled:'/sessions', SessionUpdated:'/sessions', SessionCancelled:'/sessions', ReviewReceived: currentUser?.id ? `/users/${currentUser.id}` : '/profile' }; const route = routes[item.type]; if (route && item.related_entity_id) navigate(route) } catch (failure) { toast(extractApiError(failure).message, 'error') } }
  return <><Title title="Notifications" description="Updates about requests, sessions, reviews, and the people you are learning with." /><div className="mb-4 flex justify-end"><Button variant="secondary" disabled={!data?.items?.some((item) => !item.is_read)} onClick={markAll}>Mark all as read</Button></div>{loading ? <div className="grid min-h-40 place-items-center"><Spinner /></div> : error ? <ErrorMessage error={error} onRetry={refresh} /> : data?.items?.length ? <><div className="space-y-2">{data.items.map((item) => <button key={item.id} onClick={() => open(item)} className={`w-full rounded-2xl border p-4 text-left transition hover:border-accent ${item.is_read ? 'border-slate-100 bg-white' : 'border-accent/20 bg-accent-light/40'}`}><div className="flex items-start justify-between gap-3"><div><p className="font-bold text-navy">{item.title}</p><p className="mt-1 text-sm text-slate-600">{item.message}</p><p className="mt-2 text-xs text-slate-400">{new Date(item.created_at).toLocaleString()}</p></div>{!item.is_read && <span className="mt-2 h-2.5 w-2.5 shrink-0 rounded-full bg-accent" aria-label="Unread" />}</div></button>)}</div><div className="mt-6"><Pagination page={data.page} pageSize={data.pageSize} total={data.total} onChange={setPage} /></div></> : <EmptyState title="You're all caught up" description="New activity will show up here." />}</>
}


