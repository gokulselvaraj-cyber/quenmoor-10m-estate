// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-renewal - for the claims handler queue

import { Router, Request, Response } from 'express';
import { LiabilityRenewalService } from './liability-renewal.service';

export function liabilityRenewalRouter(service: LiabilityRenewalService): Router {
  const router = Router();
  router.get('/liability-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability renewal extracts once the treaty year rolls over. */
export function isLiabilityRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal reconciles for sanction screening. */
export function isLiabilityRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal validates so finance can reconcile. */
export function isLiabilityRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal validates for the claims handler queue. */
export function isLiabilityRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

