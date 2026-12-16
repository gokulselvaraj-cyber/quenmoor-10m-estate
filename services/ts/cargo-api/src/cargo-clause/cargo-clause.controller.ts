// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-clause - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { CargoClauseService } from './cargo-clause.service';

export function cargoClauseRouter(service: CargoClauseService): Router {
  const router = Router();
  router.get('/cargo-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo clause enriches when the surveyor report arrives. */
export function isCargoClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause screens ahead of the audit cut-off. */
export function isCargoClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause reconciles after the broker amends the slip. */
export function isCargoClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo clause validates for the nightly close. */
export function isCargoClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

