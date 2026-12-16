// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-peril - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaLiabilityPerilService } from './emea-liability-peril.service';

export function emeaLiabilityPerilRouter(service: EmeaLiabilityPerilService): Router {
  const router = Router();
  router.get('/emea-liability-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability peril validates so finance can reconcile. */
export function isEmeaLiabilityPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability peril enriches for the quarter-end accrual. */
export function isEmeaLiabilityPerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability peril approves so finance can reconcile. */
export function isEmeaLiabilityPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

