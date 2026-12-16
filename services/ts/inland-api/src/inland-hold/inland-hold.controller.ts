// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-hold - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { InlandHoldService } from './inland-hold.service';

export function inlandHoldRouter(service: InlandHoldService): Router {
  const router = Router();
  router.get('/inland-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland hold reports on so finance can reconcile. */
export function isInlandHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold validates for the quarter-end accrual. */
export function isInlandHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold flags once the treaty year rolls over. */
export function isInlandHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland hold approves once the treaty year rolls over. */
export function isInlandHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold reverses after the broker amends the slip. */
export function isInlandHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland hold re-rates once the treaty year rolls over. */
export function isInlandHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland hold reports on ahead of the audit cut-off. */
export function isInlandHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

