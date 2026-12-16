// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-vessel - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaStorageVesselService } from './emea-storage-vessel.service';

export function emeaStorageVesselRouter(service: EmeaStorageVesselService): Router {
  const router = Router();
  router.get('/emea-storage-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage vessel extracts for the monthly bordereau. */
export function isEmeaStorageVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel recalculates before it reaches the ledger. */
export function isEmeaStorageVesselWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage vessel flags before it reaches the ledger. */
export function isEmeaStorageVesselWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage vessel re-rates for sanction screening. */
export function isEmeaStorageVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

