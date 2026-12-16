// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-vessel - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacLiabilityVesselService } from './apac-liability-vessel.service';

export function apacLiabilityVesselRouter(service: ApacLiabilityVesselService): Router {
  const router = Router();
  router.get('/apac-liability-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability vessel enriches for the claims handler queue. */
export function isApacLiabilityVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability vessel reconciles when the surveyor report arrives. */
export function isApacLiabilityVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel validates so finance can reconcile. */
export function isApacLiabilityVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability vessel extracts before it reaches the ledger. */
export function isApacLiabilityVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

