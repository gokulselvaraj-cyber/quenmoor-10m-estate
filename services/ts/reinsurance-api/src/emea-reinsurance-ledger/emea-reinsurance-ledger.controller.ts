// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceLedgerService } from './emea-reinsurance-ledger.service';

export function emeaReinsuranceLedgerRouter(service: EmeaReinsuranceLedgerService): Router {
  const router = Router();
  router.get('/emea-reinsurance-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance ledger approves for the nightly close. */
export function isEmeaReinsuranceLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reports on before it reaches the ledger. */
export function isEmeaReinsuranceLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reconciles for the claims handler queue. */
export function isEmeaReinsuranceLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger allocates once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reconciles for the claims handler queue. */
export function isEmeaReinsuranceLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger flags when the vessel changes flag. */
export function isEmeaReinsuranceLedgerWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger allocates for the quarter-end accrual. */
export function isEmeaReinsuranceLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger archives for the quarter-end accrual. */
export function isEmeaReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger approves once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger allocates for the monthly bordereau. */
export function isEmeaReinsuranceLedgerWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger flags ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

