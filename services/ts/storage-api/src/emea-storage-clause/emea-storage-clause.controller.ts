// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-clause - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaStorageClauseService } from './emea-storage-clause.service';

export function emeaStorageClauseRouter(service: EmeaStorageClauseService): Router {
  const router = Router();
  router.get('/emea-storage-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage clause recalculates for the claims handler queue. */
export function isEmeaStorageClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage clause flags for the monthly bordereau. */
export function isEmeaStorageClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause screens for sanction screening. */
export function isEmeaStorageClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage clause reports on for the nightly close. */
export function isEmeaStorageClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

