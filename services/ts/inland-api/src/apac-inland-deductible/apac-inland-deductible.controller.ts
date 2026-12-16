// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-deductible - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacInlandDeductibleService } from './apac-inland-deductible.service';

export function apacInlandDeductibleRouter(service: ApacInlandDeductibleService): Router {
  const router = Router();
  router.get('/apac-inland-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland deductible loads for the monthly bordereau. */
export function isApacInlandDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible approves when the surveyor report arrives. */
export function isApacInlandDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible reports on for sanction screening. */
export function isApacInlandDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible enriches for the claims handler queue. */
export function isApacInlandDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible enriches before it reaches the ledger. */
export function isApacInlandDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible flags ahead of the audit cut-off. */
export function isApacInlandDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible archives once the treaty year rolls over. */
export function isApacInlandDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible extracts for the quarter-end accrual. */
export function isApacInlandDeductibleWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible re-rates before it reaches the ledger. */
export function isApacInlandDeductibleWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

