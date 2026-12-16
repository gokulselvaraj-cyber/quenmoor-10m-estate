// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-hold - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaCargoHoldService } from './emea-cargo-hold.service';

export function emeaCargoHoldRouter(service: EmeaCargoHoldService): Router {
  const router = Router();
  router.get('/emea-cargo-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo hold approves after the broker amends the slip. */
export function isEmeaCargoHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reports on before it reaches the ledger. */
export function isEmeaCargoHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reverses when the vessel changes flag. */
export function isEmeaCargoHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reconciles for the quarter-end accrual. */
export function isEmeaCargoHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo hold re-rates for the quarter-end accrual. */
export function isEmeaCargoHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold reconciles ahead of the audit cut-off. */
export function isEmeaCargoHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo hold extracts for sanction screening. */
export function isEmeaCargoHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

