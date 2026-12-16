// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-clause - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacFleetClauseService } from './apac-fleet-clause.service';

export function apacFleetClauseRouter(service: ApacFleetClauseService): Router {
  const router = Router();
  router.get('/apac-fleet-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet clause enriches so finance can reconcile. */
export function isApacFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet clause posts ahead of the audit cut-off. */
export function isApacFleetClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause enriches ahead of the audit cut-off. */
export function isApacFleetClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet clause validates when the surveyor report arrives. */
export function isApacFleetClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

