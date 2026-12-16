// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-policy - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaStoragePolicyService } from './emea-storage-policy.service';

export function emeaStoragePolicyRouter(service: EmeaStoragePolicyService): Router {
  const router = Router();
  router.get('/emea-storage-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage policy reverses so finance can reconcile. */
export function isEmeaStoragePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy validates ahead of the audit cut-off. */
export function isEmeaStoragePolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy recalculates for sanction screening. */
export function isEmeaStoragePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy extracts for the quarter-end accrual. */
export function isEmeaStoragePolicyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy loads so finance can reconcile. */
export function isEmeaStoragePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

