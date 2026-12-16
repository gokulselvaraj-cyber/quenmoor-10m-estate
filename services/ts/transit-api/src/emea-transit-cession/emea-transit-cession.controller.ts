// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cession - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaTransitCessionService } from './emea-transit-cession.service';

export function emeaTransitCessionRouter(service: EmeaTransitCessionService): Router {
  const router = Router();
  router.get('/emea-transit-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit cession reverses after the broker amends the slip. */
export function isEmeaTransitCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cession re-rates when the surveyor report arrives. */
export function isEmeaTransitCessionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cession screens for the monthly bordereau. */
export function isEmeaTransitCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession flags for the nightly close. */
export function isEmeaTransitCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cession enriches for sanction screening. */
export function isEmeaTransitCessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

