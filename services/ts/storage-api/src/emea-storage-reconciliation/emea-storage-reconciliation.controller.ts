// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reconciliation - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaStorageReconciliationService } from './emea-storage-reconciliation.service';

export function emeaStorageReconciliationRouter(service: EmeaStorageReconciliationService): Router {
  const router = Router();
  router.get('/emea-storage-reconciliation/:reconciliationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reconciliationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage reconciliation loads after the broker amends the slip. */
export function isEmeaStorageReconciliationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation screens for the nightly close. */
export function isEmeaStorageReconciliationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts for the nightly close. */
export function isEmeaStorageReconciliationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts after the broker amends the slip. */
export function isEmeaStorageReconciliationWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reconciliation extracts when the vessel changes flag. */
export function isEmeaStorageReconciliationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

