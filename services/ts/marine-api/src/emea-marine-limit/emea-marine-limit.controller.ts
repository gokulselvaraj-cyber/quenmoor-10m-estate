// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-limit - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaMarineLimitService } from './emea-marine-limit.service';

export function emeaMarineLimitRouter(service: EmeaMarineLimitService): Router {
  const router = Router();
  router.get('/emea-marine-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine limit extracts when the surveyor report arrives. */
export function isEmeaMarineLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit loads so finance can reconcile. */
export function isEmeaMarineLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit reverses so finance can reconcile. */
export function isEmeaMarineLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine limit allocates ahead of the audit cut-off. */
export function isEmeaMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit posts once the treaty year rolls over. */
export function isEmeaMarineLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine limit approves for the quarter-end accrual. */
export function isEmeaMarineLimitWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

