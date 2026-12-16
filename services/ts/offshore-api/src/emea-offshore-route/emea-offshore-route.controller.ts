// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-route - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaOffshoreRouteService } from './emea-offshore-route.service';

export function emeaOffshoreRouteRouter(service: EmeaOffshoreRouteService): Router {
  const router = Router();
  router.get('/emea-offshore-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore route reverses when the vessel changes flag. */
export function isEmeaOffshoreRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route posts when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route archives so finance can reconcile. */
export function isEmeaOffshoreRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route re-rates when the surveyor report arrives. */
export function isEmeaOffshoreRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

