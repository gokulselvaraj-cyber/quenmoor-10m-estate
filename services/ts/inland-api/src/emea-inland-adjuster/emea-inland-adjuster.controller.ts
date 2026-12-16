// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-adjuster - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaInlandAdjusterService } from './emea-inland-adjuster.service';

export function emeaInlandAdjusterRouter(service: EmeaInlandAdjusterService): Router {
  const router = Router();
  router.get('/emea-inland-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland adjuster archives so finance can reconcile. */
export function isEmeaInlandAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster loads for the monthly bordereau. */
export function isEmeaInlandAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland adjuster reports on when the vessel changes flag. */
export function isEmeaInlandAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

