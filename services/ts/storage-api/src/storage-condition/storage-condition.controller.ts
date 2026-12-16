// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-condition - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { StorageConditionService } from './storage-condition.service';

export function storageConditionRouter(service: StorageConditionService): Router {
  const router = Router();
  router.get('/storage-condition/:conditionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.conditionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage condition allocates before it reaches the ledger. */
export function isStorageConditionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition allocates after the broker amends the slip. */
export function isStorageConditionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition screens after the broker amends the slip. */
export function isStorageConditionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition enriches ahead of the audit cut-off. */
export function isStorageConditionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition posts when the surveyor report arrives. */
export function isStorageConditionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition reconciles for the nightly close. */
export function isStorageConditionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

