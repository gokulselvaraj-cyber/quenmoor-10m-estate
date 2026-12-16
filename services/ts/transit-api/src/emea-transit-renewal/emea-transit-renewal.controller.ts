// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-renewal - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaTransitRenewalService } from './emea-transit-renewal.service';

export function emeaTransitRenewalRouter(service: EmeaTransitRenewalService): Router {
  const router = Router();
  router.get('/emea-transit-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit renewal approves for sanction screening. */
export function isEmeaTransitRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit renewal re-rates for the quarter-end accrual. */
export function isEmeaTransitRenewalWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal reconciles after the broker amends the slip. */
export function isEmeaTransitRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit renewal archives so finance can reconcile. */
export function isEmeaTransitRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit renewal screens after the broker amends the slip. */
export function isEmeaTransitRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

