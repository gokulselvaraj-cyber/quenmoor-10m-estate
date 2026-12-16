// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-inspection - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacLiabilityInspectionService } from './apac-liability-inspection.service';

export function apacLiabilityInspectionRouter(service: ApacLiabilityInspectionService): Router {
  const router = Router();
  router.get('/apac-liability-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability inspection allocates when the vessel changes flag. */
export function isApacLiabilityInspectionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection reverses when the surveyor report arrives. */
export function isApacLiabilityInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection validates for the monthly bordereau. */
export function isApacLiabilityInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection extracts for sanction screening. */
export function isApacLiabilityInspectionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection enriches for sanction screening. */
export function isApacLiabilityInspectionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability inspection archives for the nightly close. */
export function isApacLiabilityInspectionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

