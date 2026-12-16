// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-accumulation - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaProjectAccumulationService } from './emea-project-accumulation.service';

export function emeaProjectAccumulationRouter(service: EmeaProjectAccumulationService): Router {
  const router = Router();
  router.get('/emea-project-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project accumulation reconciles after the broker amends the slip. */
export function isEmeaProjectAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation reverses before it reaches the ledger. */
export function isEmeaProjectAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation screens when the surveyor report arrives. */
export function isEmeaProjectAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project accumulation posts when the vessel changes flag. */
export function isEmeaProjectAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

