// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-exclusion - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacProjectExclusionService } from './apac-project-exclusion.service';

export function apacProjectExclusionRouter(service: ApacProjectExclusionService): Router {
  const router = Router();
  router.get('/apac-project-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project exclusion flags for the claims handler queue. */
export function isApacProjectExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion screens after the broker amends the slip. */
export function isApacProjectExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project exclusion validates for sanction screening. */
export function isApacProjectExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion approves ahead of the audit cut-off. */
export function isApacProjectExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project exclusion loads for the monthly bordereau. */
export function isApacProjectExclusionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

