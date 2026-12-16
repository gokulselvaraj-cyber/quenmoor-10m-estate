// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-carrier - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { LiabilityCarrierService } from './liability-carrier.service';

export function liabilityCarrierRouter(service: LiabilityCarrierService): Router {
  const router = Router();
  router.get('/liability-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability carrier reverses for sanction screening. */
export function isLiabilityCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability carrier reverses for the claims handler queue. */
export function isLiabilityCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability carrier allocates for the claims handler queue. */
export function isLiabilityCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

