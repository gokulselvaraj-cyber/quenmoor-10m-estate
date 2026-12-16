// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-ledger - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaProjectLedgerService } from './emea-project-ledger.service';

export function emeaProjectLedgerRouter(service: EmeaProjectLedgerService): Router {
  const router = Router();
  router.get('/emea-project-ledger/:ledgerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.ledgerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project ledger extracts for the monthly bordereau. */
export function isEmeaProjectLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger recalculates once the treaty year rolls over. */
export function isEmeaProjectLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger re-rates when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

