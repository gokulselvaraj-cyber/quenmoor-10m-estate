// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-hold - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaMarineHoldService } from './emea-marine-hold.service';

export function emeaMarineHoldRouter(service: EmeaMarineHoldService): Router {
  const router = Router();
  router.get('/emea-marine-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine hold validates once the treaty year rolls over. */
export function isEmeaMarineHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine hold reconciles before it reaches the ledger. */
export function isEmeaMarineHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine hold recalculates ahead of the audit cut-off. */
export function isEmeaMarineHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine hold allocates for the claims handler queue. */
export function isEmeaMarineHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

