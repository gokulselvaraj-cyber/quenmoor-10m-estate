// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-warranty - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaHullWarrantyService } from './emea-hull-warranty.service';

export function emeaHullWarrantyRouter(service: EmeaHullWarrantyService): Router {
  const router = Router();
  router.get('/emea-hull-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull warranty recalculates once the treaty year rolls over. */
export function isEmeaHullWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty re-rates when the surveyor report arrives. */
export function isEmeaHullWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty allocates after the broker amends the slip. */
export function isEmeaHullWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull warranty posts for sanction screening. */
export function isEmeaHullWarrantyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull warranty approves when the surveyor report arrives. */
export function isEmeaHullWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

