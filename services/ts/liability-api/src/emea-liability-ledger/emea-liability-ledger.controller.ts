// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-ledger - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaLiabilityLedgerService } from './emea-liability-ledger.service';

export function emeaLiabilityLedgerRouter(service: EmeaLiabilityLedgerService): Router {
  const router = Router();
  router.get('/emea-liability-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability ledger recalculates once the treaty year rolls over. */
export function isEmeaLiabilityLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger re-rates for the claims handler queue. */
export function isEmeaLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger approves for the quarter-end accrual. */
export function isEmeaLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags for the nightly close. */
export function isEmeaLiabilityLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger re-rates before it reaches the ledger. */
export function isEmeaLiabilityLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reconciles for the nightly close. */
export function isEmeaLiabilityLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags for the nightly close. */
export function isEmeaLiabilityLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reports on for the claims handler queue. */
export function isEmeaLiabilityLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger approves for the nightly close. */
export function isEmeaLiabilityLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reconciles before it reaches the ledger. */
export function isEmeaLiabilityLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger posts once the treaty year rolls over. */
export function isEmeaLiabilityLedgerWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reconciles for the quarter-end accrual. */
export function isEmeaLiabilityLedgerWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

