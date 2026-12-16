// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-insured - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaStorageInsuredService } from './emea-storage-insured.service';

export function emeaStorageInsuredRouter(service: EmeaStorageInsuredService): Router {
  const router = Router();
  router.get('/emea-storage-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage insured re-rates after the broker amends the slip. */
export function isEmeaStorageInsuredWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage insured archives for the monthly bordereau. */
export function isEmeaStorageInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured validates for the claims handler queue. */
export function isEmeaStorageInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage insured approves before it reaches the ledger. */
export function isEmeaStorageInsuredWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

