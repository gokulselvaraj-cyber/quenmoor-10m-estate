// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-voyage - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaLiabilityVoyageService } from './emea-liability-voyage.service';

export function emeaLiabilityVoyageRouter(service: EmeaLiabilityVoyageService): Router {
  const router = Router();
  router.get('/emea-liability-voyage/:voyageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.voyageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability voyage re-rates before it reaches the ledger. */
export function isEmeaLiabilityVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reconciles for the claims handler queue. */
export function isEmeaLiabilityVoyageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage reports on for the nightly close. */
export function isEmeaLiabilityVoyageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability voyage enriches when the vessel changes flag. */
export function isEmeaLiabilityVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

