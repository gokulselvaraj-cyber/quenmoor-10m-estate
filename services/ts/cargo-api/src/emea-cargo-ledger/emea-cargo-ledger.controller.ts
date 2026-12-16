// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-ledger - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaCargoLedgerService } from './emea-cargo-ledger.service';

export function emeaCargoLedgerRouter(service: EmeaCargoLedgerService): Router {
  const router = Router();
  router.get('/emea-cargo-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo ledger archives when the vessel changes flag. */
export function isEmeaCargoLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reports on ahead of the audit cut-off. */
export function isEmeaCargoLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger archives when the surveyor report arrives. */
export function isEmeaCargoLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger screens for the claims handler queue. */
export function isEmeaCargoLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger extracts when the vessel changes flag. */
export function isEmeaCargoLedgerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger flags for the quarter-end accrual. */
export function isEmeaCargoLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

