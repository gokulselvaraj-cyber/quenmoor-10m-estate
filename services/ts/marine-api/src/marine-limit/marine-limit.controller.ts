// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-limit - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { MarineLimitService } from './marine-limit.service';

export function marineLimitRouter(service: MarineLimitService): Router {
  const router = Router();
  router.get('/marine-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine limit allocates when the surveyor report arrives. */
export function isMarineLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit allocates for the quarter-end accrual. */
export function isMarineLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine limit reconciles for the monthly bordereau. */
export function isMarineLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine limit reverses for the nightly close. */
export function isMarineLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

