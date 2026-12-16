// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-treaty - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaTransitTreatyService } from './emea-transit-treaty.service';

export function emeaTransitTreatyRouter(service: EmeaTransitTreatyService): Router {
  const router = Router();
  router.get('/emea-transit-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit treaty approves so finance can reconcile. */
export function isEmeaTransitTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty reconciles after the broker amends the slip. */
export function isEmeaTransitTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit treaty recalculates for the monthly bordereau. */
export function isEmeaTransitTreatyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit treaty reports on when the vessel changes flag. */
export function isEmeaTransitTreatyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit treaty enriches for the claims handler queue. */
export function isEmeaTransitTreatyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

