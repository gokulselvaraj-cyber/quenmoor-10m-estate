// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-peril - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaProjectPerilService } from './emea-project-peril.service';

export function emeaProjectPerilRouter(service: EmeaProjectPerilService): Router {
  const router = Router();
  router.get('/emea-project-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project peril enriches when the surveyor report arrives. */
export function isEmeaProjectPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril enriches so finance can reconcile. */
export function isEmeaProjectPerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project peril re-rates when the vessel changes flag. */
export function isEmeaProjectPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project peril posts for the nightly close. */
export function isEmeaProjectPerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project peril posts after the broker amends the slip. */
export function isEmeaProjectPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

