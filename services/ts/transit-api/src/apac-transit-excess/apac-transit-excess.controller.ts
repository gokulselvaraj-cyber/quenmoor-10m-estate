// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-excess - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacTransitExcessService } from './apac-transit-excess.service';

export function apacTransitExcessRouter(service: ApacTransitExcessService): Router {
  const router = Router();
  router.get('/apac-transit-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit excess enriches once the treaty year rolls over. */
export function isApacTransitExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess posts once the treaty year rolls over. */
export function isApacTransitExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit excess recalculates after the broker amends the slip. */
export function isApacTransitExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

