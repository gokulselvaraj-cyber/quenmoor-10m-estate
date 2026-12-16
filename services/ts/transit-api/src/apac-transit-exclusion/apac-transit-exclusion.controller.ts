// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exclusion - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacTransitExclusionService } from './apac-transit-exclusion.service';

export function apacTransitExclusionRouter(service: ApacTransitExclusionService): Router {
  const router = Router();
  router.get('/apac-transit-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit exclusion re-rates so finance can reconcile. */
export function isApacTransitExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion approves when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion archives when the vessel changes flag. */
export function isApacTransitExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion recalculates when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion reports on when the vessel changes flag. */
export function isApacTransitExclusionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion approves for the quarter-end accrual. */
export function isApacTransitExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

