// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-reconciliation - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacStorageReconciliationService } from './apac-storage-reconciliation.service';

export function apacStorageReconciliationRouter(service: ApacStorageReconciliationService): Router {
  const router = Router();
  router.get('/apac-storage-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage reconciliation re-rates for the claims handler queue. */
export function isApacStorageReconciliationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation extracts once the treaty year rolls over. */
export function isApacStorageReconciliationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation re-rates so finance can reconcile. */
export function isApacStorageReconciliationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation extracts for the claims handler queue. */
export function isApacStorageReconciliationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage reconciliation archives after the broker amends the slip. */
export function isApacStorageReconciliationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

