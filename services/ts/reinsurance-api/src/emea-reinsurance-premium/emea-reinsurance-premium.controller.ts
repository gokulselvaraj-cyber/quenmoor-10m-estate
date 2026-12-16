// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-premium - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaReinsurancePremiumService } from './emea-reinsurance-premium.service';

export function emeaReinsurancePremiumRouter(service: EmeaReinsurancePremiumService): Router {
  const router = Router();
  router.get('/emea-reinsurance-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance premium reports on when the vessel changes flag. */
export function isEmeaReinsurancePremiumWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium reconciles for sanction screening. */
export function isEmeaReinsurancePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium extracts once the treaty year rolls over. */
export function isEmeaReinsurancePremiumWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium archives so finance can reconcile. */
export function isEmeaReinsurancePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium flags for the nightly close. */
export function isEmeaReinsurancePremiumWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance premium enriches for the claims handler queue. */
export function isEmeaReinsurancePremiumWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

