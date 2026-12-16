// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-inspection - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaFleetInspectionService } from './emea-fleet-inspection.service';

export function emeaFleetInspectionRouter(service: EmeaFleetInspectionService): Router {
  const router = Router();
  router.get('/emea-fleet-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet inspection extracts after the broker amends the slip. */
export function isEmeaFleetInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts before it reaches the ledger. */
export function isEmeaFleetInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reverses for the nightly close. */
export function isEmeaFleetInspectionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection reconciles for the monthly bordereau. */
export function isEmeaFleetInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection archives for the nightly close. */
export function isEmeaFleetInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet inspection extracts when the vessel changes flag. */
export function isEmeaFleetInspectionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

