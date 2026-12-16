// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-commission - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacHullCommissionService } from './apac-hull-commission.service';

export function apacHullCommissionRouter(service: ApacHullCommissionService): Router {
  const router = Router();
  router.get('/apac-hull-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull commission extracts when the surveyor report arrives. */
export function isApacHullCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission reports on after the broker amends the slip. */
export function isApacHullCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission enriches after the broker amends the slip. */
export function isApacHullCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull commission loads when the surveyor report arrives. */
export function isApacHullCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull commission allocates for the claims handler queue. */
export function isApacHullCommissionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull commission reconciles for the nightly close. */
export function isApacHullCommissionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

