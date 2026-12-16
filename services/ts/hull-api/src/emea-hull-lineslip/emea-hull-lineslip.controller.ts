// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-lineslip - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaHullLineslipService } from './emea-hull-lineslip.service';

export function emeaHullLineslipRouter(service: EmeaHullLineslipService): Router {
  const router = Router();
  router.get('/emea-hull-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull lineslip reports on ahead of the audit cut-off. */
export function isEmeaHullLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip flags for sanction screening. */
export function isEmeaHullLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip extracts for the monthly bordereau. */
export function isEmeaHullLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip recalculates for the nightly close. */
export function isEmeaHullLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip allocates so finance can reconcile. */
export function isEmeaHullLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull lineslip allocates for the monthly bordereau. */
export function isEmeaHullLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

