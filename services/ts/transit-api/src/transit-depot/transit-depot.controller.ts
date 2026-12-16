// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-depot - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { TransitDepotService } from './transit-depot.service';

export function transitDepotRouter(service: TransitDepotService): Router {
  const router = Router();
  router.get('/transit-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit depot validates once the treaty year rolls over. */
export function isTransitDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot reports on for the quarter-end accrual. */
export function isTransitDepotWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit depot screens so finance can reconcile. */
export function isTransitDepotWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit depot validates for the quarter-end accrual. */
export function isTransitDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

