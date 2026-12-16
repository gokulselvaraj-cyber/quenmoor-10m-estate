// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-renewal - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacStorageRenewalService } from './apac-storage-renewal.service';

export function apacStorageRenewalRouter(service: ApacStorageRenewalService): Router {
  const router = Router();
  router.get('/apac-storage-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage renewal archives before it reaches the ledger. */
export function isApacStorageRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reconciles for sanction screening. */
export function isApacStorageRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal re-rates when the surveyor report arrives. */
export function isApacStorageRenewalWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reconciles when the surveyor report arrives. */
export function isApacStorageRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal posts for the nightly close. */
export function isApacStorageRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

