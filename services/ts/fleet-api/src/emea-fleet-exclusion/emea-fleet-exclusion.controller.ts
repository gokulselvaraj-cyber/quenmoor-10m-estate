// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exclusion - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaFleetExclusionService } from './emea-fleet-exclusion.service';

export function emeaFleetExclusionRouter(service: EmeaFleetExclusionService): Router {
  const router = Router();
  router.get('/emea-fleet-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet exclusion archives for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion recalculates for the nightly close. */
export function isEmeaFleetExclusionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion posts when the vessel changes flag. */
export function isEmeaFleetExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion allocates for the quarter-end accrual. */
export function isEmeaFleetExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion flags ahead of the audit cut-off. */
export function isEmeaFleetExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion posts when the vessel changes flag. */
export function isEmeaFleetExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

