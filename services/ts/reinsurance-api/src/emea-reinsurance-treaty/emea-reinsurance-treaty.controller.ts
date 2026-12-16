// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-treaty - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceTreatyService } from './emea-reinsurance-treaty.service';

export function emeaReinsuranceTreatyRouter(service: EmeaReinsuranceTreatyService): Router {
  const router = Router();
  router.get('/emea-reinsurance-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance treaty allocates after the broker amends the slip. */
export function isEmeaReinsuranceTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty posts when the vessel changes flag. */
export function isEmeaReinsuranceTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty allocates when the surveyor report arrives. */
export function isEmeaReinsuranceTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty re-rates before it reaches the ledger. */
export function isEmeaReinsuranceTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty re-rates for the monthly bordereau. */
export function isEmeaReinsuranceTreatyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance treaty reconciles before it reaches the ledger. */
export function isEmeaReinsuranceTreatyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

