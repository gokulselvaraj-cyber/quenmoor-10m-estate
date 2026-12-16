// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-clause - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaFleetClauseService } from './emea-fleet-clause.service';

export function emeaFleetClauseRouter(service: EmeaFleetClauseService): Router {
  const router = Router();
  router.get('/emea-fleet-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet clause flags for the monthly bordereau. */
export function isEmeaFleetClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause enriches for the nightly close. */
export function isEmeaFleetClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet clause enriches when the vessel changes flag. */
export function isEmeaFleetClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet clause loads when the surveyor report arrives. */
export function isEmeaFleetClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet clause allocates for the nightly close. */
export function isEmeaFleetClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

