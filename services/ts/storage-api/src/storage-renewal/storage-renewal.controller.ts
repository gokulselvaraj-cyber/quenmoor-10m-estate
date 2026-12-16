// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-renewal - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { StorageRenewalService } from './storage-renewal.service';

export function storageRenewalRouter(service: StorageRenewalService): Router {
  const router = Router();
  router.get('/storage-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage renewal re-rates for the monthly bordereau. */
export function isStorageRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal enriches when the surveyor report arrives. */
export function isStorageRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage renewal re-rates before it reaches the ledger. */
export function isStorageRenewalWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage renewal reconciles for sanction screening. */
export function isStorageRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal approves before it reaches the ledger. */
export function isStorageRenewalWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts for the monthly bordereau. */
export function isStorageRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage renewal extracts when the surveyor report arrives. */
export function isStorageRenewalWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage renewal flags for the quarter-end accrual. */
export function isStorageRenewalWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

