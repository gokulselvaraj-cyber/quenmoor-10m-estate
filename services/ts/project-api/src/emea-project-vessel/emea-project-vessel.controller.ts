// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-vessel - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaProjectVesselService } from './emea-project-vessel.service';

export function emeaProjectVesselRouter(service: EmeaProjectVesselService): Router {
  const router = Router();
  router.get('/emea-project-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project vessel flags for the monthly bordereau. */
export function isEmeaProjectVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel enriches when the vessel changes flag. */
export function isEmeaProjectVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project vessel archives for the monthly bordereau. */
export function isEmeaProjectVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project vessel recalculates before it reaches the ledger. */
export function isEmeaProjectVesselWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

