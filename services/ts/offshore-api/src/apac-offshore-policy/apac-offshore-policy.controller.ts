// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-policy - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacOffshorePolicyService } from './apac-offshore-policy.service';

export function apacOffshorePolicyRouter(service: ApacOffshorePolicyService): Router {
  const router = Router();
  router.get('/apac-offshore-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore policy enriches for sanction screening. */
export function isApacOffshorePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy allocates for the nightly close. */
export function isApacOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy loads for sanction screening. */
export function isApacOffshorePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore policy validates for the quarter-end accrual. */
export function isApacOffshorePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore policy flags so finance can reconcile. */
export function isApacOffshorePolicyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

