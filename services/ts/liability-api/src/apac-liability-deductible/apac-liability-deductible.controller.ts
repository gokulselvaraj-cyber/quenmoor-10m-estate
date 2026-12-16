// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-deductible - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacLiabilityDeductibleService } from './apac-liability-deductible.service';

export function apacLiabilityDeductibleRouter(service: ApacLiabilityDeductibleService): Router {
  const router = Router();
  router.get('/apac-liability-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability deductible enriches for the monthly bordereau. */
export function isApacLiabilityDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible enriches for the claims handler queue. */
export function isApacLiabilityDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability deductible posts ahead of the audit cut-off. */
export function isApacLiabilityDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability deductible reports on after the broker amends the slip. */
export function isApacLiabilityDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability deductible archives so finance can reconcile. */
export function isApacLiabilityDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

