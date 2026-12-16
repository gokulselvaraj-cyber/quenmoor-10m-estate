// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-instalment - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { StorageInstalmentService } from './storage-instalment.service';

export function storageInstalmentRouter(service: StorageInstalmentService): Router {
  const router = Router();
  router.get('/storage-instalment/:instalmentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.instalmentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage instalment flags before it reaches the ledger. */
export function isStorageInstalmentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage instalment archives when the surveyor report arrives. */
export function isStorageInstalmentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment screens after the broker amends the slip. */
export function isStorageInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment posts for the quarter-end accrual. */
export function isStorageInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment screens for the quarter-end accrual. */
export function isStorageInstalmentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage instalment reports on ahead of the audit cut-off. */
export function isStorageInstalmentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage instalment reverses for the quarter-end accrual. */
export function isStorageInstalmentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

