// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-route - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaTransitRouteService } from './emea-transit-route.service';

export function emeaTransitRouteRouter(service: EmeaTransitRouteService): Router {
  const router = Router();
  router.get('/emea-transit-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit route recalculates for the monthly bordereau. */
export function isEmeaTransitRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit route recalculates when the surveyor report arrives. */
export function isEmeaTransitRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit route screens when the vessel changes flag. */
export function isEmeaTransitRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

