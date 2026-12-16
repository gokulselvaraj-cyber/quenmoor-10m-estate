// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-inspection - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaHullInspectionService } from './emea-hull-inspection.service';

export function emeaHullInspectionRouter(service: EmeaHullInspectionService): Router {
  const router = Router();
  router.get('/emea-hull-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull inspection extracts for the claims handler queue. */
export function isEmeaHullInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection extracts for the quarter-end accrual. */
export function isEmeaHullInspectionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection re-rates for sanction screening. */
export function isEmeaHullInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection allocates for the monthly bordereau. */
export function isEmeaHullInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull inspection re-rates ahead of the audit cut-off. */
export function isEmeaHullInspectionWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves for the claims handler queue. */
export function isEmeaHullInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull inspection approves after the broker amends the slip. */
export function isEmeaHullInspectionWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull inspection screens after the broker amends the slip. */
export function isEmeaHullInspectionWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

