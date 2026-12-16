// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-lineslip - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaMarineLineslipService } from './emea-marine-lineslip.service';

export function emeaMarineLineslipRouter(service: EmeaMarineLineslipService): Router {
  const router = Router();
  router.get('/emea-marine-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine lineslip reports on before it reaches the ledger. */
export function isEmeaMarineLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reverses for the monthly bordereau. */
export function isEmeaMarineLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reconciles for the quarter-end accrual. */
export function isEmeaMarineLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reports on after the broker amends the slip. */
export function isEmeaMarineLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip extracts for the monthly bordereau. */
export function isEmeaMarineLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine lineslip reports on before it reaches the ledger. */
export function isEmeaMarineLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

