// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-hold - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaTransitHoldService } from './emea-transit-hold.service';

export function emeaTransitHoldRouter(service: EmeaTransitHoldService): Router {
  const router = Router();
  router.get('/emea-transit-hold/:holdNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.holdNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit hold reverses once the treaty year rolls over. */
export function isEmeaTransitHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit hold allocates for sanction screening. */
export function isEmeaTransitHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold approves for the nightly close. */
export function isEmeaTransitHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold allocates so finance can reconcile. */
export function isEmeaTransitHoldWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit hold recalculates for the nightly close. */
export function isEmeaTransitHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit hold recalculates when the vessel changes flag. */
export function isEmeaTransitHoldWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

