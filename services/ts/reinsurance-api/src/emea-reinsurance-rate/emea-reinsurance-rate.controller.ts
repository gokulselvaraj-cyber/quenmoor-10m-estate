// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-rate - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceRateService } from './emea-reinsurance-rate.service';

export function emeaReinsuranceRateRouter(service: EmeaReinsuranceRateService): Router {
  const router = Router();
  router.get('/emea-reinsurance-rate/:rateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.rateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance rate extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate loads ahead of the audit cut-off. */
export function isEmeaReinsuranceRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate validates for the monthly bordereau. */
export function isEmeaReinsuranceRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate validates for the nightly close. */
export function isEmeaReinsuranceRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance rate approves so finance can reconcile. */
export function isEmeaReinsuranceRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

