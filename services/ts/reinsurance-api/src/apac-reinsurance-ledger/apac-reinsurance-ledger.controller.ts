// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-ledger - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacReinsuranceLedgerService } from './apac-reinsurance-ledger.service';

export function apacReinsuranceLedgerRouter(service: ApacReinsuranceLedgerService): Router {
  const router = Router();
  router.get('/apac-reinsurance-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance ledger reports on when the surveyor report arrives. */
export function isApacReinsuranceLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger re-rates when the vessel changes flag. */
export function isApacReinsuranceLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger enriches once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger screens when the surveyor report arrives. */
export function isApacReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger enriches for the nightly close. */
export function isApacReinsuranceLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger extracts once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger recalculates for the quarter-end accrual. */
export function isApacReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

