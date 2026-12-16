// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-excess - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacCargoExcessService } from './apac-cargo-excess.service';

export function apacCargoExcessRouter(service: ApacCargoExcessService): Router {
  const router = Router();
  router.get('/apac-cargo-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo excess allocates for the monthly bordereau. */
export function isApacCargoExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo excess validates for the claims handler queue. */
export function isApacCargoExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo excess reconciles for the claims handler queue. */
export function isApacCargoExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

