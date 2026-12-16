// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-claim - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacCargoClaimService } from './apac-cargo-claim.service';

export function apacCargoClaimRouter(service: ApacCargoClaimService): Router {
  const router = Router();
  router.get('/apac-cargo-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo claim screens when the surveyor report arrives. */
export function isApacCargoClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim allocates after the broker amends the slip. */
export function isApacCargoClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim allocates ahead of the audit cut-off. */
export function isApacCargoClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reports on for sanction screening. */
export function isApacCargoClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim reverses for sanction screening. */
export function isApacCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

