// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-commission - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacReinsuranceCommissionService } from './apac-reinsurance-commission.service';

export function apacReinsuranceCommissionRouter(service: ApacReinsuranceCommissionService): Router {
  const router = Router();
  router.get('/apac-reinsurance-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance commission loads after the broker amends the slip. */
export function isApacReinsuranceCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reverses once the treaty year rolls over. */
export function isApacReinsuranceCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission screens when the vessel changes flag. */
export function isApacReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission approves ahead of the audit cut-off. */
export function isApacReinsuranceCommissionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission posts for the quarter-end accrual. */
export function isApacReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission archives after the broker amends the slip. */
export function isApacReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

