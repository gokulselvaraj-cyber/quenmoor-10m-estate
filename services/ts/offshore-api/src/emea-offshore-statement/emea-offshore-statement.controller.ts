// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-statement - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaOffshoreStatementService } from './emea-offshore-statement.service';

export function emeaOffshoreStatementRouter(service: EmeaOffshoreStatementService): Router {
  const router = Router();
  router.get('/emea-offshore-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore statement extracts for the quarter-end accrual. */
export function isEmeaOffshoreStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement re-rates so finance can reconcile. */
export function isEmeaOffshoreStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore statement allocates for the quarter-end accrual. */
export function isEmeaOffshoreStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore statement recalculates so finance can reconcile. */
export function isEmeaOffshoreStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore statement validates so finance can reconcile. */
export function isEmeaOffshoreStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

