// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-policy - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacReinsurancePolicyService } from './apac-reinsurance-policy.service';

export function apacReinsurancePolicyRouter(service: ApacReinsurancePolicyService): Router {
  const router = Router();
  router.get('/apac-reinsurance-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance policy loads for the monthly bordereau. */
export function isApacReinsurancePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reconciles before it reaches the ledger. */
export function isApacReinsurancePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reports on when the vessel changes flag. */
export function isApacReinsurancePolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy posts for the quarter-end accrual. */
export function isApacReinsurancePolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy archives for the claims handler queue. */
export function isApacReinsurancePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reports on when the vessel changes flag. */
export function isApacReinsurancePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

