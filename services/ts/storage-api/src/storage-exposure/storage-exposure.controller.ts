// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exposure - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { StorageExposureService } from './storage-exposure.service';

export function storageExposureRouter(service: StorageExposureService): Router {
  const router = Router();
  router.get('/storage-exposure/:exposureNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exposureNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage exposure re-rates for the nightly close. */
export function isStorageExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure re-rates ahead of the audit cut-off. */
export function isStorageExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure screens before it reaches the ledger. */
export function isStorageExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

