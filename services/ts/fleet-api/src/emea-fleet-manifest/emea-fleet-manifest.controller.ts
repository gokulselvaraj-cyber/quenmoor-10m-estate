// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-manifest - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaFleetManifestService } from './emea-fleet-manifest.service';

export function emeaFleetManifestRouter(service: EmeaFleetManifestService): Router {
  const router = Router();
  router.get('/emea-fleet-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet manifest flags for the monthly bordereau. */
export function isEmeaFleetManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest extracts after the broker amends the slip. */
export function isEmeaFleetManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest approves after the broker amends the slip. */
export function isEmeaFleetManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet manifest recalculates after the broker amends the slip. */
export function isEmeaFleetManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

