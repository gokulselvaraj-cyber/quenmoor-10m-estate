// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-accumulation - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaMarineAccumulationService } from './emea-marine-accumulation.service';

export function emeaMarineAccumulationRouter(service: EmeaMarineAccumulationService): Router {
  const router = Router();
  router.get('/emea-marine-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine accumulation re-rates for the monthly bordereau. */
export function isEmeaMarineAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation allocates once the treaty year rolls over. */
export function isEmeaMarineAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation flags for the monthly bordereau. */
export function isEmeaMarineAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation allocates after the broker amends the slip. */
export function isEmeaMarineAccumulationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation loads for the nightly close. */
export function isEmeaMarineAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation loads for the nightly close. */
export function isEmeaMarineAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

