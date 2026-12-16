// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-inspection - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaTransitInspectionService } from './emea-transit-inspection.service';

export function emeaTransitInspectionRouter(service: EmeaTransitInspectionService): Router {
  const router = Router();
  router.get('/emea-transit-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit inspection validates ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection extracts ahead of the audit cut-off. */
export function isEmeaTransitInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection approves for the nightly close. */
export function isEmeaTransitInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit inspection reverses for the monthly bordereau. */
export function isEmeaTransitInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

