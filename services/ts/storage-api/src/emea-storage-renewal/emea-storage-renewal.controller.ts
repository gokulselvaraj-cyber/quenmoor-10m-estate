// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-renewal - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaStorageRenewalService } from './emea-storage-renewal.service';

export function emeaStorageRenewalRouter(service: EmeaStorageRenewalService): Router {
  const router = Router();
  router.get('/emea-storage-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage renewal allocates for the claims handler queue. */
export function isEmeaStorageRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage renewal posts before it reaches the ledger. */
export function isEmeaStorageRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal screens ahead of the audit cut-off. */
export function isEmeaStorageRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage renewal screens before it reaches the ledger. */
export function isEmeaStorageRenewalWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage renewal archives once the treaty year rolls over. */
export function isEmeaStorageRenewalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

