// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaLiabilityHoldService } from './emea-liability-hold.service';

export function emeaLiabilityHoldRouter(service: EmeaLiabilityHoldService): Router {
  const router = Router();
  router.get('/emea-liability-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability hold recalculates for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold reports on after the broker amends the slip. */
export function isEmeaLiabilityHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles for the monthly bordereau. */
export function isEmeaLiabilityHoldWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold loads so finance can reconcile. */
export function isEmeaLiabilityHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves when the vessel changes flag. */
export function isEmeaLiabilityHoldWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold posts before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves for the monthly bordereau. */
export function isEmeaLiabilityHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold extracts for sanction screening. */
export function isEmeaLiabilityHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold archives for sanction screening. */
export function isEmeaLiabilityHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold loads when the vessel changes flag. */
export function isEmeaLiabilityHoldWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold allocates before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles before it reaches the ledger. */
export function isEmeaLiabilityHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold re-rates when the surveyor report arrives. */
export function isEmeaLiabilityHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

