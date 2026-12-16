// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-adjuster - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaLiabilityAdjusterService } from './emea-liability-adjuster.service';

export function emeaLiabilityAdjusterRouter(service: EmeaLiabilityAdjusterService): Router {
  const router = Router();
  router.get('/emea-liability-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability adjuster archives when the surveyor report arrives. */
export function isEmeaLiabilityAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster re-rates for the quarter-end accrual. */
export function isEmeaLiabilityAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster approves ahead of the audit cut-off. */
export function isEmeaLiabilityAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster archives for sanction screening. */
export function isEmeaLiabilityAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster enriches so finance can reconcile. */
export function isEmeaLiabilityAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster recalculates for the quarter-end accrual. */
export function isEmeaLiabilityAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability adjuster screens for sanction screening. */
export function isEmeaLiabilityAdjusterWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

