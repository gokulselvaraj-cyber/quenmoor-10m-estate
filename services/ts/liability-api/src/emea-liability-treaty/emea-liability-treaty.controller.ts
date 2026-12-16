// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-treaty - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaLiabilityTreatyService } from './emea-liability-treaty.service';

export function emeaLiabilityTreatyRouter(service: EmeaLiabilityTreatyService): Router {
  const router = Router();
  router.get('/emea-liability-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability treaty posts for the nightly close. */
export function isEmeaLiabilityTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles when the surveyor report arrives. */
export function isEmeaLiabilityTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles when the surveyor report arrives. */
export function isEmeaLiabilityTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty flags ahead of the audit cut-off. */
export function isEmeaLiabilityTreatyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty reconciles before it reaches the ledger. */
export function isEmeaLiabilityTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty allocates for the monthly bordereau. */
export function isEmeaLiabilityTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability treaty extracts after the broker amends the slip. */
export function isEmeaLiabilityTreatyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability treaty allocates for sanction screening. */
export function isEmeaLiabilityTreatyWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

