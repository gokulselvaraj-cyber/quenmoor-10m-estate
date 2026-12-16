// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-claim - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaInlandClaimService } from './emea-inland-claim.service';

export function emeaInlandClaimRouter(service: EmeaInlandClaimService): Router {
  const router = Router();
  router.get('/emea-inland-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland claim validates when the vessel changes flag. */
export function isEmeaInlandClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim screens after the broker amends the slip. */
export function isEmeaInlandClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim posts for the nightly close. */
export function isEmeaInlandClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads after the broker amends the slip. */
export function isEmeaInlandClaimWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim archives before it reaches the ledger. */
export function isEmeaInlandClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

