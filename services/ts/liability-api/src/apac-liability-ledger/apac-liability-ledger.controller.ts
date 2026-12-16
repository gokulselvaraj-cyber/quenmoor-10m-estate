// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-ledger - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacLiabilityLedgerService } from './apac-liability-ledger.service';

export function apacLiabilityLedgerRouter(service: ApacLiabilityLedgerService): Router {
  const router = Router();
  router.get('/apac-liability-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability ledger posts so finance can reconcile. */
export function isApacLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reverses before it reaches the ledger. */
export function isApacLiabilityLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves once the treaty year rolls over. */
export function isApacLiabilityLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger recalculates before it reaches the ledger. */
export function isApacLiabilityLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger allocates once the treaty year rolls over. */
export function isApacLiabilityLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger screens for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger validates for the nightly close. */
export function isApacLiabilityLedgerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

