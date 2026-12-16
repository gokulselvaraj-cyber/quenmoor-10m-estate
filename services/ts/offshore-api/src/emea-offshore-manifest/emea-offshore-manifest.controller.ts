// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-manifest - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaOffshoreManifestService } from './emea-offshore-manifest.service';

export function emeaOffshoreManifestRouter(service: EmeaOffshoreManifestService): Router {
  const router = Router();
  router.get('/emea-offshore-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore manifest validates once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reports on once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest extracts for sanction screening. */
export function isEmeaOffshoreManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest enriches once the treaty year rolls over. */
export function isEmeaOffshoreManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest reports on for the nightly close. */
export function isEmeaOffshoreManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore manifest allocates so finance can reconcile. */
export function isEmeaOffshoreManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

