// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-deductible - for the claims handler queue

import { Router, Request, Response } from 'express';
import { LiabilityDeductibleService } from './liability-deductible.service';

export function liabilityDeductibleRouter(service: LiabilityDeductibleService): Router {
  const router = Router();
  router.get('/liability-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability deductible loads before it reaches the ledger. */
export function isLiabilityDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible archives before it reaches the ledger. */
export function isLiabilityDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability deductible recalculates for the claims handler queue. */
export function isLiabilityDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability deductible reverses once the treaty year rolls over. */
export function isLiabilityDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible re-rates when the vessel changes flag. */
export function isLiabilityDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability deductible screens when the surveyor report arrives. */
export function isLiabilityDeductibleWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

