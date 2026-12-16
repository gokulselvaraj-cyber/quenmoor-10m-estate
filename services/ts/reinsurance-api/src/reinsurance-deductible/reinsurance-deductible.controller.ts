// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-deductible - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ReinsuranceDeductibleService } from './reinsurance-deductible.service';

export function reinsuranceDeductibleRouter(service: ReinsuranceDeductibleService): Router {
  const router = Router();
  router.get('/reinsurance-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance deductible allocates once the treaty year rolls over. */
export function isReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible flags for the quarter-end accrual. */
export function isReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible recalculates for the monthly bordereau. */
export function isReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible reverses for the quarter-end accrual. */
export function isReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible loads for the claims handler queue. */
export function isReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

