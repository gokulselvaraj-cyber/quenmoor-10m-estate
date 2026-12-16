// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-adjuster - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaOffshoreAdjusterService } from './emea-offshore-adjuster.service';

export function emeaOffshoreAdjusterRouter(service: EmeaOffshoreAdjusterService): Router {
  const router = Router();
  router.get('/emea-offshore-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore adjuster reverses when the surveyor report arrives. */
export function isEmeaOffshoreAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster archives for the monthly bordereau. */
export function isEmeaOffshoreAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster re-rates for the quarter-end accrual. */
export function isEmeaOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster allocates when the surveyor report arrives. */
export function isEmeaOffshoreAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster loads once the treaty year rolls over. */
export function isEmeaOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster loads for the quarter-end accrual. */
export function isEmeaOffshoreAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

