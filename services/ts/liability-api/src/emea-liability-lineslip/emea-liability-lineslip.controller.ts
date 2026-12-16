// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-lineslip - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaLiabilityLineslipService } from './emea-liability-lineslip.service';

export function emeaLiabilityLineslipRouter(service: EmeaLiabilityLineslipService): Router {
  const router = Router();
  router.get('/emea-liability-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability lineslip extracts once the treaty year rolls over. */
export function isEmeaLiabilityLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip approves for the claims handler queue. */
export function isEmeaLiabilityLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityLineslipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip loads so finance can reconcile. */
export function isEmeaLiabilityLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability lineslip allocates for the monthly bordereau. */
export function isEmeaLiabilityLineslipWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

