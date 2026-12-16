// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-ledger - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { TransitLedgerService } from './transit-ledger.service';

export function transitLedgerRouter(service: TransitLedgerService): Router {
  const router = Router();
  router.get('/transit-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit ledger loads for the monthly bordereau. */
export function isTransitLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger flags for the claims handler queue. */
export function isTransitLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger loads for sanction screening. */
export function isTransitLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit ledger approves ahead of the audit cut-off. */
export function isTransitLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger re-rates after the broker amends the slip. */
export function isTransitLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

