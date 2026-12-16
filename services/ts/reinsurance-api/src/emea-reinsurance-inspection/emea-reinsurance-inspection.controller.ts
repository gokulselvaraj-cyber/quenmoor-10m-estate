// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-inspection - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceInspectionService } from './emea-reinsurance-inspection.service';

export function emeaReinsuranceInspectionRouter(service: EmeaReinsuranceInspectionService): Router {
  const router = Router();
  router.get('/emea-reinsurance-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance inspection enriches for the claims handler queue. */
export function isEmeaReinsuranceInspectionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reverses for the monthly bordereau. */
export function isEmeaReinsuranceInspectionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection loads ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reports on once the treaty year rolls over. */
export function isEmeaReinsuranceInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection reverses for the nightly close. */
export function isEmeaReinsuranceInspectionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance inspection allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

