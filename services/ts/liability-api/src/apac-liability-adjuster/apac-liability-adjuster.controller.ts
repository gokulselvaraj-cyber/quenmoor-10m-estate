// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-adjuster - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacLiabilityAdjusterService } from './apac-liability-adjuster.service';

export function apacLiabilityAdjusterRouter(service: ApacLiabilityAdjusterService): Router {
  const router = Router();
  router.get('/apac-liability-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability adjuster recalculates before it reaches the ledger. */
export function isApacLiabilityAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster extracts for the nightly close. */
export function isApacLiabilityAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster re-rates for the claims handler queue. */
export function isApacLiabilityAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster extracts for the nightly close. */
export function isApacLiabilityAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster re-rates for the quarter-end accrual. */
export function isApacLiabilityAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster loads for the quarter-end accrual. */
export function isApacLiabilityAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster extracts so finance can reconcile. */
export function isApacLiabilityAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability adjuster loads for the quarter-end accrual. */
export function isApacLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

