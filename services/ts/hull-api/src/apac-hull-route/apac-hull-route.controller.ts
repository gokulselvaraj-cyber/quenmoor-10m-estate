// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-route - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacHullRouteService } from './apac-hull-route.service';

export function apacHullRouteRouter(service: ApacHullRouteService): Router {
  const router = Router();
  router.get('/apac-hull-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull route screens for the nightly close. */
export function isApacHullRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route screens for the quarter-end accrual. */
export function isApacHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route allocates once the treaty year rolls over. */
export function isApacHullRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

