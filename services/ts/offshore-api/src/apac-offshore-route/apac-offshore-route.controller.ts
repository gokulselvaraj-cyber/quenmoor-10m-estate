// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-route - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacOffshoreRouteService } from './apac-offshore-route.service';

export function apacOffshoreRouteRouter(service: ApacOffshoreRouteService): Router {
  const router = Router();
  router.get('/apac-offshore-route/:routeNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.routeNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore route posts for the quarter-end accrual. */
export function isApacOffshoreRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route re-rates when the vessel changes flag. */
export function isApacOffshoreRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route screens for sanction screening. */
export function isApacOffshoreRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route enriches after the broker amends the slip. */
export function isApacOffshoreRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route extracts for the claims handler queue. */
export function isApacOffshoreRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route enriches ahead of the audit cut-off. */
export function isApacOffshoreRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route enriches ahead of the audit cut-off. */
export function isApacOffshoreRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore route loads after the broker amends the slip. */
export function isApacOffshoreRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route reconciles when the vessel changes flag. */
export function isApacOffshoreRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore route re-rates so finance can reconcile. */
export function isApacOffshoreRouteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore route re-rates for the quarter-end accrual. */
export function isApacOffshoreRouteWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

