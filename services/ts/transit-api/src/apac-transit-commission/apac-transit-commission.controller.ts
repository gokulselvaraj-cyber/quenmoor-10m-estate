// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-commission - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacTransitCommissionService } from './apac-transit-commission.service';

export function apacTransitCommissionRouter(service: ApacTransitCommissionService): Router {
  const router = Router();
  router.get('/apac-transit-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit commission screens when the surveyor report arrives. */
export function isApacTransitCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission approves after the broker amends the slip. */
export function isApacTransitCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission approves when the vessel changes flag. */
export function isApacTransitCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit commission posts for the quarter-end accrual. */
export function isApacTransitCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

