// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-rate - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaLiabilityRateService } from './emea-liability-rate.service';

export function emeaLiabilityRateRouter(service: EmeaLiabilityRateService): Router {
  const router = Router();
  router.get('/emea-liability-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability rate archives when the surveyor report arrives. */
export function isEmeaLiabilityRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate flags when the surveyor report arrives. */
export function isEmeaLiabilityRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate re-rates once the treaty year rolls over. */
export function isEmeaLiabilityRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability rate posts once the treaty year rolls over. */
export function isEmeaLiabilityRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

