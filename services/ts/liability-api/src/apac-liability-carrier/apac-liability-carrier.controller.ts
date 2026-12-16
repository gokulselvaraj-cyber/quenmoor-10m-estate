// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-carrier - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacLiabilityCarrierService } from './apac-liability-carrier.service';

export function apacLiabilityCarrierRouter(service: ApacLiabilityCarrierService): Router {
  const router = Router();
  router.get('/apac-liability-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability carrier allocates after the broker amends the slip. */
export function isApacLiabilityCarrierWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability carrier recalculates when the surveyor report arrives. */
export function isApacLiabilityCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier approves once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier re-rates once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier enriches once the treaty year rolls over. */
export function isApacLiabilityCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier flags after the broker amends the slip. */
export function isApacLiabilityCarrierWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability carrier validates for sanction screening. */
export function isApacLiabilityCarrierWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

