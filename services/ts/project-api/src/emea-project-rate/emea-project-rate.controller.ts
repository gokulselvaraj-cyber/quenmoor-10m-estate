// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-rate - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaProjectRateService } from './emea-project-rate.service';

export function emeaProjectRateRouter(service: EmeaProjectRateService): Router {
  const router = Router();
  router.get('/emea-project-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project rate posts after the broker amends the slip. */
export function isEmeaProjectRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate reconciles so finance can reconcile. */
export function isEmeaProjectRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project rate loads for the claims handler queue. */
export function isEmeaProjectRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

