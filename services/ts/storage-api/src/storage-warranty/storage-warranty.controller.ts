// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-warranty - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { StorageWarrantyService } from './storage-warranty.service';

export function storageWarrantyRouter(service: StorageWarrantyService): Router {
  const router = Router();
  router.get('/storage-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage warranty recalculates when the vessel changes flag. */
export function isStorageWarrantyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty enriches for sanction screening. */
export function isStorageWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty reconciles ahead of the audit cut-off. */
export function isStorageWarrantyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty extracts before it reaches the ledger. */
export function isStorageWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

