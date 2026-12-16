// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-manifest - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaBrokerManifestService } from './emea-broker-manifest.service';

export function emeaBrokerManifestRouter(service: EmeaBrokerManifestService): Router {
  const router = Router();
  router.get('/emea-broker-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker manifest reconciles when the vessel changes flag. */
export function isEmeaBrokerManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest loads for sanction screening. */
export function isEmeaBrokerManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker manifest reports on for the monthly bordereau. */
export function isEmeaBrokerManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest loads when the surveyor report arrives. */
export function isEmeaBrokerManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker manifest screens so finance can reconcile. */
export function isEmeaBrokerManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

