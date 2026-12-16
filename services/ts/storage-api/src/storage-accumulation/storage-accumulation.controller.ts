// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-accumulation - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { StorageAccumulationService } from './storage-accumulation.service';

export function storageAccumulationRouter(service: StorageAccumulationService): Router {
  const router = Router();
  router.get('/storage-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage accumulation reports on ahead of the audit cut-off. */
export function isStorageAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation re-rates before it reaches the ledger. */
export function isStorageAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation approves when the surveyor report arrives. */
export function isStorageAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation allocates before it reaches the ledger. */
export function isStorageAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

