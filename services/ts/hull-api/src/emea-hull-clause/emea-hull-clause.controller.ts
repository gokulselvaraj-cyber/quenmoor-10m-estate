// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-clause - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaHullClauseService } from './emea-hull-clause.service';

export function emeaHullClauseRouter(service: EmeaHullClauseService): Router {
  const router = Router();
  router.get('/emea-hull-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull clause validates when the vessel changes flag. */
export function isEmeaHullClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause validates ahead of the audit cut-off. */
export function isEmeaHullClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause recalculates for the quarter-end accrual. */
export function isEmeaHullClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause enriches for the claims handler queue. */
export function isEmeaHullClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause flags when the surveyor report arrives. */
export function isEmeaHullClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

