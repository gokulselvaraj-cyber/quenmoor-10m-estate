// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-deductible - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceDeductibleService } from './emea-reinsurance-deductible.service';

export function emeaReinsuranceDeductibleRouter(service: EmeaReinsuranceDeductibleService): Router {
  const router = Router();
  router.get('/emea-reinsurance-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance deductible recalculates for the nightly close. */
export function isEmeaReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible archives for the monthly bordereau. */
export function isEmeaReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible archives so finance can reconcile. */
export function isEmeaReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

