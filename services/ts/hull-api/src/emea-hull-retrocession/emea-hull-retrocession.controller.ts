// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-retrocession - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaHullRetrocessionService } from './emea-hull-retrocession.service';

export function emeaHullRetrocessionRouter(service: EmeaHullRetrocessionService): Router {
  const router = Router();
  router.get('/emea-hull-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull retrocession flags before it reaches the ledger. */
export function isEmeaHullRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession reverses when the vessel changes flag. */
export function isEmeaHullRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession recalculates for the monthly bordereau. */
export function isEmeaHullRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession re-rates after the broker amends the slip. */
export function isEmeaHullRetrocessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession re-rates when the surveyor report arrives. */
export function isEmeaHullRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull retrocession screens for sanction screening. */
export function isEmeaHullRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

