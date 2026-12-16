// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-clause - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacOffshoreClauseService } from './apac-offshore-clause.service';

export function apacOffshoreClauseRouter(service: ApacOffshoreClauseService): Router {
  const router = Router();
  router.get('/apac-offshore-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore clause enriches for the quarter-end accrual. */
export function isApacOffshoreClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause archives so finance can reconcile. */
export function isApacOffshoreClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reconciles after the broker amends the slip. */
export function isApacOffshoreClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reports on before it reaches the ledger. */
export function isApacOffshoreClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause loads when the surveyor report arrives. */
export function isApacOffshoreClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore clause validates for sanction screening. */
export function isApacOffshoreClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

