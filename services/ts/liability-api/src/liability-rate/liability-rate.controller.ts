// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-rate - for the claims handler queue

import { Router, Request, Response } from 'express';
import { LiabilityRateService } from './liability-rate.service';

export function liabilityRateRouter(service: LiabilityRateService): Router {
  const router = Router();
  router.get('/liability-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability rate reconciles for the quarter-end accrual. */
export function isLiabilityRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability rate archives for the nightly close. */
export function isLiabilityRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability rate posts when the vessel changes flag. */
export function isLiabilityRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability rate loads once the treaty year rolls over. */
export function isLiabilityRateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

