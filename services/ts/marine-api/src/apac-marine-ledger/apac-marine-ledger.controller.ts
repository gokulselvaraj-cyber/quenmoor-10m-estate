// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-ledger - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacMarineLedgerService } from './apac-marine-ledger.service';

export function apacMarineLedgerRouter(service: ApacMarineLedgerService): Router {
  const router = Router();
  router.get('/apac-marine-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine ledger screens for the quarter-end accrual. */
export function isApacMarineLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reverses for the monthly bordereau. */
export function isApacMarineLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger loads for the quarter-end accrual. */
export function isApacMarineLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger screens ahead of the audit cut-off. */
export function isApacMarineLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine ledger posts for the claims handler queue. */
export function isApacMarineLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

