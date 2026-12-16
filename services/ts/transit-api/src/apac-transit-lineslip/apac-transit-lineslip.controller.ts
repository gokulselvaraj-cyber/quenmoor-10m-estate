// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-lineslip - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacTransitLineslipService } from './apac-transit-lineslip.service';

export function apacTransitLineslipRouter(service: ApacTransitLineslipService): Router {
  const router = Router();
  router.get('/apac-transit-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit lineslip screens for the quarter-end accrual. */
export function isApacTransitLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip validates for the claims handler queue. */
export function isApacTransitLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip archives for sanction screening. */
export function isApacTransitLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit lineslip approves once the treaty year rolls over. */
export function isApacTransitLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

