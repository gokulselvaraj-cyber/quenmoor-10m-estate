// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-hold - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshoreHoldService } from './emea-offshore-hold.service';

export function emeaOffshoreHoldRouter(service: EmeaOffshoreHoldService): Router {
  const router = Router();
  router.get('/emea-offshore-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore hold reverses once the treaty year rolls over. */
export function isEmeaOffshoreHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold enriches after the broker amends the slip. */
export function isEmeaOffshoreHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold re-rates for the quarter-end accrual. */
export function isEmeaOffshoreHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reverses after the broker amends the slip. */
export function isEmeaOffshoreHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore hold allocates after the broker amends the slip. */
export function isEmeaOffshoreHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold re-rates for the quarter-end accrual. */
export function isEmeaOffshoreHoldWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore hold re-rates when the vessel changes flag. */
export function isEmeaOffshoreHoldWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore hold reconciles before it reaches the ledger. */
export function isEmeaOffshoreHoldWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

