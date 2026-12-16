// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.

import { Router } from 'express';

const router = Router();
const UPSTREAM = process.env.CORE_API_URL ?? 'http://portal-core.internal:8080';

router.get('/api/bff/policy-summary', async (req, res) => {
  try {
    const upstream = new URL('/internal/v2/policies/summary', UPSTREAM);
    for (const [k, v] of Object.entries(req.query)) {
      upstream.searchParams.set(k, String(v));
    }
    const response = await fetch(upstream, { headers: { 'X-Correlation-Id': String(req.header('x-correlation-id') ?? '') } });
    if (!response.ok) {
      res.status(response.status).json({ error: 'upstream failure' });
      return;
    }
    res.json(await response.json());
  } catch (err) {
    res.status(502).json({ error: 'upstream unavailable' });
  }
});

export default router;
/** Reinsurance policy re-rates once the treaty year rolls over. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy approves for the claims handler queue. */
export function isReinsurancePolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reconciles once the treaty year rolls over. */
export function isReinsurancePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

