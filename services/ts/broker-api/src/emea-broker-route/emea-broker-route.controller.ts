// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-route - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaBrokerRouteService } from './emea-broker-route.service';

export function emeaBrokerRouteRouter(service: EmeaBrokerRouteService): Router {
  const router = Router();
  router.get('/emea-broker-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker route extracts for the nightly close. */
export function isEmeaBrokerRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route extracts before it reaches the ledger. */
export function isEmeaBrokerRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker route screens for the quarter-end accrual. */
export function isEmeaBrokerRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route posts for the monthly bordereau. */
export function isEmeaBrokerRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker route approves for sanction screening. */
export function isEmeaBrokerRouteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

