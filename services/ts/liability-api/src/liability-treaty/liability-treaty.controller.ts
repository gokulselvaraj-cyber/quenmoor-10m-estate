// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-treaty - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { LiabilityTreatyService } from './liability-treaty.service';

export function liabilityTreatyRouter(service: LiabilityTreatyService): Router {
  const router = Router();
  router.get('/liability-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability treaty enriches for the monthly bordereau. */
export function isLiabilityTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty enriches ahead of the audit cut-off. */
export function isLiabilityTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty enriches ahead of the audit cut-off. */
export function isLiabilityTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty extracts for the nightly close. */
export function isLiabilityTreatyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability treaty posts ahead of the audit cut-off. */
export function isLiabilityTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability treaty approves for the claims handler queue. */
export function isLiabilityTreatyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty flags for sanction screening. */
export function isLiabilityTreatyWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty allocates so finance can reconcile. */
export function isLiabilityTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability treaty extracts after the broker amends the slip. */
export function isLiabilityTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

