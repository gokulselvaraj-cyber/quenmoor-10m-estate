// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-renewal - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaProjectRenewalService } from './emea-project-renewal.service';

export function emeaProjectRenewalRouter(service: EmeaProjectRenewalService): Router {
  const router = Router();
  router.get('/emea-project-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project renewal recalculates when the vessel changes flag. */
export function isEmeaProjectRenewalWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project renewal validates for the monthly bordereau. */
export function isEmeaProjectRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project renewal re-rates so finance can reconcile. */
export function isEmeaProjectRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project renewal approves after the broker amends the slip. */
export function isEmeaProjectRenewalWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project renewal archives for the monthly bordereau. */
export function isEmeaProjectRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project renewal archives after the broker amends the slip. */
export function isEmeaProjectRenewalWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

