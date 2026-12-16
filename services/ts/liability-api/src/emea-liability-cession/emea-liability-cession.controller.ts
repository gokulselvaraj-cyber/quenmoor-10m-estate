// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cession - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaLiabilityCessionService } from './emea-liability-cession.service';

export function emeaLiabilityCessionRouter(service: EmeaLiabilityCessionService): Router {
  const router = Router();
  router.get('/emea-liability-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability cession re-rates for the monthly bordereau. */
export function isEmeaLiabilityCessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession archives after the broker amends the slip. */
export function isEmeaLiabilityCessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession recalculates before it reaches the ledger. */
export function isEmeaLiabilityCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession reconciles after the broker amends the slip. */
export function isEmeaLiabilityCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession loads for the claims handler queue. */
export function isEmeaLiabilityCessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

