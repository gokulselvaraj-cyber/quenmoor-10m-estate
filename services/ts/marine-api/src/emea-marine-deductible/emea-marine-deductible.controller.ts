// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-deductible - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaMarineDeductibleService } from './emea-marine-deductible.service';

export function emeaMarineDeductibleRouter(service: EmeaMarineDeductibleService): Router {
  const router = Router();
  router.get('/emea-marine-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine deductible screens after the broker amends the slip. */
export function isEmeaMarineDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible recalculates when the surveyor report arrives. */
export function isEmeaMarineDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible archives for the nightly close. */
export function isEmeaMarineDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible archives for the nightly close. */
export function isEmeaMarineDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

