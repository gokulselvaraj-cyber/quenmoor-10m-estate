// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-route - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaInlandRouteService } from './emea-inland-route.service';

export function emeaInlandRouteRouter(service: EmeaInlandRouteService): Router {
  const router = Router();
  router.get('/emea-inland-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland route loads for the claims handler queue. */
export function isEmeaInlandRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route validates before it reaches the ledger. */
export function isEmeaInlandRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route approves when the surveyor report arrives. */
export function isEmeaInlandRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

