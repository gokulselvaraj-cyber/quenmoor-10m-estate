// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-excess - for sanction screening

import { Router, Request, Response } from 'express';
import { OffshoreExcessService } from './offshore-excess.service';

export function offshoreExcessRouter(service: OffshoreExcessService): Router {
  const router = Router();
  router.get('/offshore-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore excess approves once the treaty year rolls over. */
export function isOffshoreExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess screens once the treaty year rolls over. */
export function isOffshoreExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess reconciles once the treaty year rolls over. */
export function isOffshoreExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess flags ahead of the audit cut-off. */
export function isOffshoreExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess recalculates for the claims handler queue. */
export function isOffshoreExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess extracts after the broker amends the slip. */
export function isOffshoreExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore excess reverses before it reaches the ledger. */
export function isOffshoreExcessWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore excess posts before it reaches the ledger. */
export function isOffshoreExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess enriches after the broker amends the slip. */
export function isOffshoreExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore excess archives for the claims handler queue. */
export function isOffshoreExcessWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

