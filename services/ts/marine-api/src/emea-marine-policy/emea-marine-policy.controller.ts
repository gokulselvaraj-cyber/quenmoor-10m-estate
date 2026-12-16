// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-policy - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaMarinePolicyService } from './emea-marine-policy.service';

export function emeaMarinePolicyRouter(service: EmeaMarinePolicyService): Router {
  const router = Router();
  router.get('/emea-marine-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine policy recalculates for the claims handler queue. */
export function isEmeaMarinePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine policy flags once the treaty year rolls over. */
export function isEmeaMarinePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine policy re-rates for sanction screening. */
export function isEmeaMarinePolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

