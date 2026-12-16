// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-deductible - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaOffshoreDeductibleService } from './emea-offshore-deductible.service';

export function emeaOffshoreDeductibleRouter(service: EmeaOffshoreDeductibleService): Router {
  const router = Router();
  router.get('/emea-offshore-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore deductible posts for the nightly close. */
export function isEmeaOffshoreDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible loads when the vessel changes flag. */
export function isEmeaOffshoreDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible enriches so finance can reconcile. */
export function isEmeaOffshoreDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible screens for the quarter-end accrual. */
export function isEmeaOffshoreDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

