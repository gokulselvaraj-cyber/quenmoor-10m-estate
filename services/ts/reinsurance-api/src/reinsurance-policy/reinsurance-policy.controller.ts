// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-policy - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ReinsurancePolicyService } from './reinsurance-policy.service';

export function reinsurancePolicyRouter(service: ReinsurancePolicyService): Router {
  const router = Router();
  router.get('/reinsurance-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance policy reconciles for the nightly close. */
export function isReinsurancePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy loads after the broker amends the slip. */
export function isReinsurancePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reverses so finance can reconcile. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reverses for sanction screening. */
export function isReinsurancePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy archives for the monthly bordereau. */
export function isReinsurancePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

