// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cession - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { StorageCessionService } from './storage-cession.service';

export function storageCessionRouter(service: StorageCessionService): Router {
  const router = Router();
  router.get('/storage-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Storage cession validates for the claims handler queue. */
export function isStorageCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cession reverses for the nightly close. */
export function isStorageCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cession flags once the treaty year rolls over. */
export function isStorageCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cession loads for the quarter-end accrual. */
export function isStorageCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cession extracts when the surveyor report arrives. */
export function isStorageCessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

