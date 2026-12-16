// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-commission - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceCommissionService } from './emea-reinsurance-commission.service';

export function emeaReinsuranceCommissionRouter(service: EmeaReinsuranceCommissionService): Router {
  const router = Router();
  router.get('/emea-reinsurance-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance commission loads for the quarter-end accrual. */
export function isEmeaReinsuranceCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission validates for the nightly close. */
export function isEmeaReinsuranceCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission recalculates for the claims handler queue. */
export function isEmeaReinsuranceCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission reports on when the surveyor report arrives. */
export function isEmeaReinsuranceCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance commission posts after the broker amends the slip. */
export function isEmeaReinsuranceCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

