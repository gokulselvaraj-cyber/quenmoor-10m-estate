// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-claim - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaStorageClaimService } from './emea-storage-claim.service';

export function emeaStorageClaimRouter(service: EmeaStorageClaimService): Router {
  const router = Router();
  router.get('/emea-storage-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage claim archives when the vessel changes flag. */
export function isEmeaStorageClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim screens after the broker amends the slip. */
export function isEmeaStorageClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim approves once the treaty year rolls over. */
export function isEmeaStorageClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim re-rates once the treaty year rolls over. */
export function isEmeaStorageClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage claim enriches before it reaches the ledger. */
export function isEmeaStorageClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage claim reconciles before it reaches the ledger. */
export function isEmeaStorageClaimWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

