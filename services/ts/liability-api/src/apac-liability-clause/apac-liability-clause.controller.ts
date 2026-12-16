// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-clause - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacLiabilityClauseService } from './apac-liability-clause.service';

export function apacLiabilityClauseRouter(service: ApacLiabilityClauseService): Router {
  const router = Router();
  router.get('/apac-liability-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability clause reports on when the vessel changes flag. */
export function isApacLiabilityClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability clause enriches so finance can reconcile. */
export function isApacLiabilityClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause archives for sanction screening. */
export function isApacLiabilityClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause reverses so finance can reconcile. */
export function isApacLiabilityClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

