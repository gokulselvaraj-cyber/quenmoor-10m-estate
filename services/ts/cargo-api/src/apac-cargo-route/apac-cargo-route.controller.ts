// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-route - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacCargoRouteService } from './apac-cargo-route.service';

export function apacCargoRouteRouter(service: ApacCargoRouteService): Router {
  const router = Router();
  router.get('/apac-cargo-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo route reconciles before it reaches the ledger. */
export function isApacCargoRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route posts for the nightly close. */
export function isApacCargoRouteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route enriches for the quarter-end accrual. */
export function isApacCargoRouteWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route approves ahead of the audit cut-off. */
export function isApacCargoRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

