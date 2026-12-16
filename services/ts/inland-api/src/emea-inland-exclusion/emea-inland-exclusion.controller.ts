// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-exclusion - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaInlandExclusionService } from './emea-inland-exclusion.service';

export function emeaInlandExclusionRouter(service: EmeaInlandExclusionService): Router {
  const router = Router();
  router.get('/emea-inland-exclusion/:exclusionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exclusionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland exclusion archives when the vessel changes flag. */
export function isEmeaInlandExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion archives for the nightly close. */
export function isEmeaInlandExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion enriches when the vessel changes flag. */
export function isEmeaInlandExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland exclusion screens when the vessel changes flag. */
export function isEmeaInlandExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

