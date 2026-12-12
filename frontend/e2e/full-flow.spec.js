import { expect, test } from '@playwright/test'
import fs from 'node:fs/promises'
import path from 'node:path'

const seedPassword = process.env.E2E_SEED_PASSWORD || 'SkillBridge-Local-Seed-2026!'
const adminEmail = process.env.E2E_ADMIN_EMAIL || 'admin@example.test'
const adminPassword = process.env.E2E_ADMIN_PASSWORD || 'SkillBridge-Admin-2026!'
const screenshots = path.resolve(process.cwd(), '../docs/screenshots')
const consoleErrors = []

function watchConsole(page, label) {
  page.on('console', (message) => { if (message.type() === 'error') consoleErrors.push(`${label}: ${message.text()}`) })
  page.on('pageerror', (error) => consoleErrors.push(`${label}: ${error.message}`))
}

async function signIn(page, email) {
  await page.goto('/login')
  await page.getByLabel('Email').fill(email)
  await page.getByLabel('Password').fill(email === adminEmail ? adminPassword : seedPassword)
  await page.getByRole('button', { name: 'Sign in' }).click()
  await expect(page).toHaveURL(/dashboard/)
  await expect(page.getByRole('heading', { name: /welcome,/i })).toBeVisible()
}

async function capture(page, name) {
  await page.waitForLoadState('networkidle')
  await page.screenshot({ path: path.join(screenshots, name), fullPage: true })
  const fits = await page.evaluate(() => document.documentElement.scrollWidth <= window.innerWidth)
  expect(fits, `${name} has horizontal page overflow`).toBeTruthy()
}

test('seeded users complete a full exchange and admin can suspend a member', async ({ browser, baseURL }) => {
  await fs.mkdir(screenshots, { recursive: true })

  const guestDesktop = await browser.newContext({ viewport: { width: 1440, height: 1000 } })
  const guestPage = await guestDesktop.newPage(); watchConsole(guestPage, 'guest desktop')
  await guestPage.goto('/')
  await expect(guestPage.getByRole('heading', { name: /trade what you know/i })).toBeVisible()
  await capture(guestPage, 'landing-desktop.png')
  await guestPage.goto('/login'); await expect(guestPage.getByRole('heading', { name: 'Welcome back' })).toBeVisible(); await capture(guestPage, 'login-desktop.png')
  await guestPage.goto('/register'); await expect(guestPage.getByRole('heading', { name: 'Create your account' })).toBeVisible(); await capture(guestPage, 'register-desktop.png')

  const guestMobile = await browser.newContext({ viewport: { width: 375, height: 812 } })
  const guestMobilePage = await guestMobile.newPage(); watchConsole(guestMobilePage, 'guest mobile')
  await guestMobilePage.goto('/'); await capture(guestMobilePage, 'landing-mobile.png')
  await guestMobilePage.goto('/login'); await capture(guestMobilePage, 'login-mobile.png')
  await guestMobilePage.goto('/register'); await capture(guestMobilePage, 'register-mobile.png')

  const avaContext = await browser.newContext({ viewport: { width: 1440, height: 1000 } })
  const ava = await avaContext.newPage(); watchConsole(ava, 'Ava')
  await signIn(ava, 'ava@example.test')
  await ava.goto('/users')
  await expect(ava.getByRole('link', { name: 'Noah Hassan' })).toBeVisible()
  const noahCard = ava.getByRole('link', { name: 'Noah Hassan' }).locator('xpath=ancestor::section[1]')
  await expect(noahCard.getByText('Can teach').locator('..').getByText('UI/UX')).toBeVisible()
  await expect(noahCard.getByText('Can learn').locator('..').getByText('C++')).toBeVisible()
  await expect(ava.getByLabel('Compatibility score 100%').first()).toBeVisible()
  await ava.getByRole('button', { name: 'weighted' }).click()
  await expect(ava.getByLabel('Compatibility score 83%').first()).toBeVisible()
  await ava.getByRole('button', { name: 'mutual' }).click()
  await ava.getByRole('link', { name: 'Noah Hassan' }).click()
  await expect(ava.getByRole('heading', { level: 1, name: 'Noah Hassan' })).toBeVisible()
  await ava.getByRole('button', { name: 'Send exchange request' }).click()
  await ava.getByRole('dialog').getByLabel('Your message').fill('I can teach C++ in exchange for UI/UX.')
  await ava.getByRole('dialog').getByRole('button', { name: 'Send request' }).click()
  await expect(ava.getByText('Exchange request sent')).toBeVisible()

  const noahContext = await browser.newContext({ viewport: { width: 1440, height: 1000 } })
  const noah = await noahContext.newPage(); watchConsole(noah, 'Noah')
  await signIn(noah, 'noah@example.test')
  await noah.goto('/exchanges')
  const incoming = noah.getByText('I can teach C++ in exchange for UI/UX.').locator('xpath=../..')
  await expect(incoming.getByRole('button', { name: 'Accept' })).toBeVisible()
  await incoming.getByRole('button', { name: 'Accept' }).click()
  await expect(noah.getByText('Request accepted')).toBeVisible()

  await ava.goto('/sessions')
  const acceptedOption = ava.getByLabel('Accepted exchange').getByRole('option').filter({ hasText: /Request #\d+ · member #3/ })
  await ava.getByLabel('Accepted exchange').selectOption(await acceptedOption.getAttribute('value'))
  await ava.getByLabel('Teacher').selectOption({ label: 'Me' })
  await ava.getByLabel('Skill').selectOption({ label: 'C++' })
  await ava.getByLabel('Date and time').fill('2099-01-01T12:00')
  await ava.getByLabel('Details').fill('First lesson')
  await ava.getByRole('button', { name: 'Schedule session' }).click()
  await expect(ava.getByText('Session scheduled')).toBeVisible()
  await expect(ava.getByText('First lesson')).toBeVisible()
  await ava.getByRole('button', { name: 'Start session' }).click()
  await expect(ava.getByText('Session marked in progress')).toBeVisible()
  await ava.getByRole('button', { name: 'Completed' }).click()
  await expect(ava.getByText('Session marked completed')).toBeVisible()
  await ava.getByRole('tab', { name: 'History' }).click()
  await expect(ava.getByText('Session #1')).toBeVisible()

  await ava.goto('/exchanges')
  await ava.getByRole('tab', { name: 'Outgoing' }).click()
  const outgoing = ava.getByText('I can teach C++ in exchange for UI/UX.').locator('xpath=../..')
  await expect(outgoing.getByRole('button', { name: 'Complete' })).toBeVisible()
  await outgoing.getByRole('button', { name: 'Complete' }).click()
  await expect(ava.getByText('Request completed')).toBeVisible()
  await outgoing.getByRole('button', { name: 'Leave a review' }).click()
  await ava.getByRole('dialog').getByLabel('Your review').fill('Great exchange.')
  await ava.getByRole('dialog').getByRole('button', { name: 'Submit review' }).click()
  await expect(ava.getByText('Review submitted')).toBeVisible()

  await noah.reload()
  await expect(noah.getByRole('button', { name: 'Leave a review' })).toBeVisible()
  await noah.getByRole('button', { name: 'Leave a review' }).click()
  await noah.getByRole('dialog').getByLabel('Your review').fill('Excellent partner.')
  await noah.getByRole('dialog').getByRole('button', { name: 'Submit review' }).click()
  await expect(noah.getByText('Review submitted')).toBeVisible()

  const avaState = await avaContext.storageState()
  const mobileUserContext = await browser.newContext({ viewport: { width: 375, height: 812 }, storageState: avaState })
  const mobileUser = await mobileUserContext.newPage(); watchConsole(mobileUser, 'Ava mobile')
  const userRoutes = [
    ['/dashboard', 'dashboard'], ['/profile', 'profile'], ['/users', 'browse-users'], ['/users/3', 'user-details'],
    ['/exchanges', 'exchange-requests'], ['/sessions', 'learning-sessions'], ['/notifications', 'notifications'],
  ]
  for (const [route, name] of userRoutes) {
    await ava.goto(route); await capture(ava, `${name}-desktop.png`)
    await mobileUser.goto(route); await expect(mobileUser.locator('#main-content')).toBeVisible(); await capture(mobileUser, `${name}-mobile.png`)
  }

  const adminContext = await browser.newContext({ viewport: { width: 1440, height: 1000 } })
  const admin = await adminContext.newPage(); watchConsole(admin, 'admin')
  await signIn(admin, adminEmail)
  await admin.goto('/admin')
  await expect(admin.getByRole('heading', { name: 'Admin dashboard' })).toBeVisible()
  await capture(admin, 'admin-dashboard-desktop.png')
  const adminMobileContext = await browser.newContext({ viewport: { width: 375, height: 812 }, storageState: await adminContext.storageState() })
  const adminMobile = await adminMobileContext.newPage(); watchConsole(adminMobile, 'admin mobile')
  await adminMobile.goto('/admin'); await capture(adminMobile, 'admin-dashboard-mobile.png')
  await admin.getByRole('tab', { name: 'Users' }).click()
  const noahRow = admin.getByRole('row').filter({ hasText: 'Noah Hassan' })
  await expect(noahRow.getByRole('button', { name: 'Suspend' })).toBeVisible()
  await noahRow.getByRole('button', { name: 'Suspend' }).click()
  await admin.getByRole('dialog').getByRole('button', { name: 'Suspend account' }).click()
  await expect(admin.getByText('User status updated')).toBeVisible()

  await admin.getByRole('tab', { name: 'Skills' }).click(); await capture(admin, 'admin-skills-desktop.png')
  await admin.getByRole('tab', { name: 'Reports' }).click(); await capture(admin, 'admin-reports-desktop.png')
  await admin.getByRole('tab', { name: 'Exchanges' }).click(); await capture(admin, 'admin-exchanges-desktop.png')

  expect(consoleErrors, `Browser console errors:\n${consoleErrors.join('\n')}`).toEqual([])
  for (const context of [guestDesktop, guestMobile, avaContext, noahContext, mobileUserContext, adminContext, adminMobileContext]) await context.close()
  expect(baseURL).toBe('http://localhost:5173')
})

