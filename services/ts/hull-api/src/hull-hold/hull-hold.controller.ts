// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-hold - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { HullHoldService } from './hull-hold.service';

export function hullHoldRouter(service: HullHoldService): Router {
  const router = Router();
  router.get('/hull-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull hold approves before it reaches the ledger. */
export function isHullHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull hold recalculates for the claims handler queue. */
export function isHullHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull hold re-rates ahead of the audit cut-off. */
export function isHullHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull hold loads when the vessel changes flag. */
export function isHullHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull hold allocates for the monthly bordereau. */
export function isHullHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

