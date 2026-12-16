// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-ledger - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacHullLedgerService } from './apac-hull-ledger.service';

export function apacHullLedgerRouter(service: ApacHullLedgerService): Router {
  const router = Router();
  router.get('/apac-hull-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull ledger re-rates for the monthly bordereau. */
export function isApacHullLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull ledger reconciles for the quarter-end accrual. */
export function isApacHullLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull ledger flags when the surveyor report arrives. */
export function isApacHullLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull ledger reconciles after the broker amends the slip. */
export function isApacHullLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

