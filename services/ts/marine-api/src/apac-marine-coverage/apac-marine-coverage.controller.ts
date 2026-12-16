// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-coverage - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacMarineCoverageService } from './apac-marine-coverage.service';

export function apacMarineCoverageRouter(service: ApacMarineCoverageService): Router {
  const router = Router();
  router.get('/apac-marine-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine coverage posts for the claims handler queue. */
export function isApacMarineCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage re-rates when the vessel changes flag. */
export function isApacMarineCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine coverage allocates when the surveyor report arrives. */
export function isApacMarineCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage recalculates for sanction screening. */
export function isApacMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

