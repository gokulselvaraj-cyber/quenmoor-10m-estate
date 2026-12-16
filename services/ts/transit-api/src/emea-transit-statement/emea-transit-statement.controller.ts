// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-statement - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaTransitStatementService } from './emea-transit-statement.service';

export function emeaTransitStatementRouter(service: EmeaTransitStatementService): Router {
  const router = Router();
  router.get('/emea-transit-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit statement validates for sanction screening. */
export function isEmeaTransitStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement extracts before it reaches the ledger. */
export function isEmeaTransitStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement re-rates for the quarter-end accrual. */
export function isEmeaTransitStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement extracts once the treaty year rolls over. */
export function isEmeaTransitStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

