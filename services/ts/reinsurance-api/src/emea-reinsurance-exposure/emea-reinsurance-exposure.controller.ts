// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-exposure - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceExposureService } from './emea-reinsurance-exposure.service';

export function emeaReinsuranceExposureRouter(service: EmeaReinsuranceExposureService): Router {
  const router = Router();
  router.get('/emea-reinsurance-exposure/:exposureNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exposureNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance exposure reports on when the surveyor report arrives. */
export function isEmeaReinsuranceExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure extracts for sanction screening. */
export function isEmeaReinsuranceExposureWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure posts for the monthly bordereau. */
export function isEmeaReinsuranceExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure approves so finance can reconcile. */
export function isEmeaReinsuranceExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance exposure reports on once the treaty year rolls over. */
export function isEmeaReinsuranceExposureWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

