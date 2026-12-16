// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-carrier - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaOffshoreCarrierService } from './emea-offshore-carrier.service';

export function emeaOffshoreCarrierRouter(service: EmeaOffshoreCarrierService): Router {
  const router = Router();
  router.get('/emea-offshore-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore carrier extracts ahead of the audit cut-off. */
export function isEmeaOffshoreCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier posts for sanction screening. */
export function isEmeaOffshoreCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier archives once the treaty year rolls over. */
export function isEmeaOffshoreCarrierWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore carrier validates for the nightly close. */
export function isEmeaOffshoreCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

