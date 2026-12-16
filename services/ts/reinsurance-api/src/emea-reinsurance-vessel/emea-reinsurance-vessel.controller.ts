// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-vessel - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceVesselService } from './emea-reinsurance-vessel.service';

export function emeaReinsuranceVesselRouter(service: EmeaReinsuranceVesselService): Router {
  const router = Router();
  router.get('/emea-reinsurance-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance vessel loads when the surveyor report arrives. */
export function isEmeaReinsuranceVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel extracts for the claims handler queue. */
export function isEmeaReinsuranceVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel screens for the claims handler queue. */
export function isEmeaReinsuranceVesselWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance vessel loads ahead of the audit cut-off. */
export function isEmeaReinsuranceVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

