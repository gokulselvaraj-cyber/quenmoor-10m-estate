// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaOffshoreVoyageService } from './emea-offshore-voyage.service';

export function emeaOffshoreVoyageRouter(service: EmeaOffshoreVoyageService): Router {
  const router = Router();
  router.get('/emea-offshore-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore voyage reconciles so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage extracts for the nightly close. */
export function isEmeaOffshoreVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reports on once the treaty year rolls over. */
export function isEmeaOffshoreVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage archives so finance can reconcile. */
export function isEmeaOffshoreVoyageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags for sanction screening. */
export function isEmeaOffshoreVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage archives for the nightly close. */
export function isEmeaOffshoreVoyageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage re-rates for the claims handler queue. */
export function isEmeaOffshoreVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags when the surveyor report arrives. */
export function isEmeaOffshoreVoyageWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reports on for the monthly bordereau. */
export function isEmeaOffshoreVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reconciles when the surveyor report arrives. */
export function isEmeaOffshoreVoyageWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

