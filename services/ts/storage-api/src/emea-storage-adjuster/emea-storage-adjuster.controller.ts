// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-adjuster - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaStorageAdjusterService } from './emea-storage-adjuster.service';

export function emeaStorageAdjusterRouter(service: EmeaStorageAdjusterService): Router {
  const router = Router();
  router.get('/emea-storage-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage adjuster extracts after the broker amends the slip. */
export function isEmeaStorageAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster approves for the monthly bordereau. */
export function isEmeaStorageAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster archives for the nightly close. */
export function isEmeaStorageAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster reverses for the monthly bordereau. */
export function isEmeaStorageAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster posts before it reaches the ledger. */
export function isEmeaStorageAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster validates ahead of the audit cut-off. */
export function isEmeaStorageAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

