// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-deductible - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { CargoDeductibleService } from './cargo-deductible.service';

export function cargoDeductibleRouter(service: CargoDeductibleService): Router {
  const router = Router();
  router.get('/cargo-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Cargo deductible extracts ahead of the audit cut-off. */
export function isCargoDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible validates for the monthly bordereau. */
export function isCargoDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible archives for the quarter-end accrual. */
export function isCargoDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo deductible allocates after the broker amends the slip. */
export function isCargoDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

