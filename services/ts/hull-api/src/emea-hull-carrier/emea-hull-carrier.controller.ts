// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-carrier - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaHullCarrierService } from './emea-hull-carrier.service';

export function emeaHullCarrierRouter(service: EmeaHullCarrierService): Router {
  const router = Router();
  router.get('/emea-hull-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull carrier reports on when the vessel changes flag. */
export function isEmeaHullCarrierWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reconciles for sanction screening. */
export function isEmeaHullCarrierWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier reverses once the treaty year rolls over. */
export function isEmeaHullCarrierWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull carrier re-rates after the broker amends the slip. */
export function isEmeaHullCarrierWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

