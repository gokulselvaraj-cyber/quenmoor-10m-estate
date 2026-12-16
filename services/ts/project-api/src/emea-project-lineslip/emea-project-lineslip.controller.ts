// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-lineslip - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaProjectLineslipService } from './emea-project-lineslip.service';

export function emeaProjectLineslipRouter(service: EmeaProjectLineslipService): Router {
  const router = Router();
  router.get('/emea-project-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project lineslip enriches when the vessel changes flag. */
export function isEmeaProjectLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip flags for the claims handler queue. */
export function isEmeaProjectLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip re-rates for the quarter-end accrual. */
export function isEmeaProjectLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project lineslip reverses for the monthly bordereau. */
export function isEmeaProjectLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project lineslip reconciles ahead of the audit cut-off. */
export function isEmeaProjectLineslipWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

