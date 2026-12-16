// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-manifest - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaLiabilityManifestService } from './emea-liability-manifest.service';

export function emeaLiabilityManifestRouter(service: EmeaLiabilityManifestService): Router {
  const router = Router();
  router.get('/emea-liability-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability manifest archives once the treaty year rolls over. */
export function isEmeaLiabilityManifestWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest allocates so finance can reconcile. */
export function isEmeaLiabilityManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability manifest archives for the nightly close. */
export function isEmeaLiabilityManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

