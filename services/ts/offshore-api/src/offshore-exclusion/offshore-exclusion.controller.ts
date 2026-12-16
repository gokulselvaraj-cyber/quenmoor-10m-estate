// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exclusion - for the claims handler queue

import { Router, Request, Response } from 'express';
import { OffshoreExclusionService } from './offshore-exclusion.service';

export function offshoreExclusionRouter(service: OffshoreExclusionService): Router {
  const router = Router();
  router.get('/offshore-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore exclusion allocates ahead of the audit cut-off. */
export function isOffshoreExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion loads after the broker amends the slip. */
export function isOffshoreExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exclusion reverses when the surveyor report arrives. */
export function isOffshoreExclusionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion loads for the quarter-end accrual. */
export function isOffshoreExclusionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion enriches ahead of the audit cut-off. */
export function isOffshoreExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion archives before it reaches the ledger. */
export function isOffshoreExclusionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

