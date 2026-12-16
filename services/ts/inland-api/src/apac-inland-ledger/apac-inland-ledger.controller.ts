// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-ledger - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacInlandLedgerService } from './apac-inland-ledger.service';

export function apacInlandLedgerRouter(service: ApacInlandLedgerService): Router {
  const router = Router();
  router.get('/apac-inland-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland ledger reconciles ahead of the audit cut-off. */
export function isApacInlandLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger flags after the broker amends the slip. */
export function isApacInlandLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reverses for the nightly close. */
export function isApacInlandLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger flags ahead of the audit cut-off. */
export function isApacInlandLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

