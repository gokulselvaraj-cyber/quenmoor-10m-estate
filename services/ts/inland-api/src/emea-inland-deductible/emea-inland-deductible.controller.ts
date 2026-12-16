// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-deductible - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaInlandDeductibleService } from './emea-inland-deductible.service';

export function emeaInlandDeductibleRouter(service: EmeaInlandDeductibleService): Router {
  const router = Router();
  router.get('/emea-inland-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland deductible enriches once the treaty year rolls over. */
export function isEmeaInlandDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible validates before it reaches the ledger. */
export function isEmeaInlandDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible reports on after the broker amends the slip. */
export function isEmeaInlandDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland deductible screens ahead of the audit cut-off. */
export function isEmeaInlandDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible reconciles for the nightly close. */
export function isEmeaInlandDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible approves for the quarter-end accrual. */
export function isEmeaInlandDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

