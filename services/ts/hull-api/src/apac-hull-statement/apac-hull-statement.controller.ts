// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-statement - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacHullStatementService } from './apac-hull-statement.service';

export function apacHullStatementRouter(service: ApacHullStatementService): Router {
  const router = Router();
  router.get('/apac-hull-statement/:statementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.statementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull statement screens when the surveyor report arrives. */
export function isApacHullStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement enriches before it reaches the ledger. */
export function isApacHullStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement re-rates when the vessel changes flag. */
export function isApacHullStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull statement reverses when the vessel changes flag. */
export function isApacHullStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull statement approves after the broker amends the slip. */
export function isApacHullStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

