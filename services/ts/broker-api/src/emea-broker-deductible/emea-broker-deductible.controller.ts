// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-deductible - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaBrokerDeductibleService } from './emea-broker-deductible.service';

export function emeaBrokerDeductibleRouter(service: EmeaBrokerDeductibleService): Router {
  const router = Router();
  router.get('/emea-broker-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker deductible reports on ahead of the audit cut-off. */
export function isEmeaBrokerDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker deductible reports on for the quarter-end accrual. */
export function isEmeaBrokerDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker deductible allocates for sanction screening. */
export function isEmeaBrokerDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

