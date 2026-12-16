// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacLiabilityCommissionService } from './apac-liability-commission.service';

export function apacLiabilityCommissionRouter(service: ApacLiabilityCommissionService): Router {
  const router = Router();
  router.get('/apac-liability-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability commission screens ahead of the audit cut-off. */
export function isApacLiabilityCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on after the broker amends the slip. */
export function isApacLiabilityCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission allocates for sanction screening. */
export function isApacLiabilityCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission posts when the vessel changes flag. */
export function isApacLiabilityCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission reconciles when the vessel changes flag. */
export function isApacLiabilityCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission reconciles when the vessel changes flag. */
export function isApacLiabilityCommissionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on when the surveyor report arrives. */
export function isApacLiabilityCommissionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability commission posts for the quarter-end accrual. */
export function isApacLiabilityCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

