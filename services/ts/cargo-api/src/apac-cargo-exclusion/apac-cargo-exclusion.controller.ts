// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-exclusion - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacCargoExclusionService } from './apac-cargo-exclusion.service';

export function apacCargoExclusionRouter(service: ApacCargoExclusionService): Router {
  const router = Router();
  router.get('/apac-cargo-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo exclusion loads when the vessel changes flag. */
export function isApacCargoExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion loads ahead of the audit cut-off. */
export function isApacCargoExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion enriches so finance can reconcile. */
export function isApacCargoExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo exclusion re-rates when the vessel changes flag. */
export function isApacCargoExclusionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

