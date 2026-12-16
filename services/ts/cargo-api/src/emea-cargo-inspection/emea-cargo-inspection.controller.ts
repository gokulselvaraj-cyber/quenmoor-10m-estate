// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-inspection - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaCargoInspectionService } from './emea-cargo-inspection.service';

export function emeaCargoInspectionRouter(service: EmeaCargoInspectionService): Router {
  const router = Router();
  router.get('/emea-cargo-inspection/:inspectionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.inspectionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo inspection enriches ahead of the audit cut-off. */
export function isEmeaCargoInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection approves for the monthly bordereau. */
export function isEmeaCargoInspectionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo inspection reverses when the surveyor report arrives. */
export function isEmeaCargoInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

