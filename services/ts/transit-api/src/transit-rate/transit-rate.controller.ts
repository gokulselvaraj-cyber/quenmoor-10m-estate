// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-rate - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { TransitRateService } from './transit-rate.service';

export function transitRateRouter(service: TransitRateService): Router {
  const router = Router();
  router.get('/transit-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit rate flags before it reaches the ledger. */
export function isTransitRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit rate approves for the quarter-end accrual. */
export function isTransitRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate recalculates when the surveyor report arrives. */
export function isTransitRateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit rate allocates for the monthly bordereau. */
export function isTransitRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

