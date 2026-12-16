// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-statement - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaHullStatementService } from './emea-hull-statement.service';

export function emeaHullStatementRouter(service: EmeaHullStatementService): Router {
  const router = Router();
  router.get('/emea-hull-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull statement allocates when the vessel changes flag. */
export function isEmeaHullStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement validates after the broker amends the slip. */
export function isEmeaHullStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull statement enriches for the claims handler queue. */
export function isEmeaHullStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull statement extracts when the vessel changes flag. */
export function isEmeaHullStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull statement reconciles for the monthly bordereau. */
export function isEmeaHullStatementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

