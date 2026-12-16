// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-claim - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacTransitClaimService } from './apac-transit-claim.service';

export function apacTransitClaimRouter(service: ApacTransitClaimService): Router {
  const router = Router();
  router.get('/apac-transit-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit claim recalculates for the quarter-end accrual. */
export function isApacTransitClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim approves so finance can reconcile. */
export function isApacTransitClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim screens for the quarter-end accrual. */
export function isApacTransitClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim allocates ahead of the audit cut-off. */
export function isApacTransitClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim reconciles for the monthly bordereau. */
export function isApacTransitClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit claim recalculates for the monthly bordereau. */
export function isApacTransitClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim reverses for sanction screening. */
export function isApacTransitClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim recalculates for the monthly bordereau. */
export function isApacTransitClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

