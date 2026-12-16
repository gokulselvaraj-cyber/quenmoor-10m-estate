// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-deductible - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacOffshoreDeductibleService } from './apac-offshore-deductible.service';

export function apacOffshoreDeductibleRouter(service: ApacOffshoreDeductibleService): Router {
  const router = Router();
  router.get('/apac-offshore-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore deductible loads for the quarter-end accrual. */
export function isApacOffshoreDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reports on for sanction screening. */
export function isApacOffshoreDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reverses before it reaches the ledger. */
export function isApacOffshoreDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible re-rates before it reaches the ledger. */
export function isApacOffshoreDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

