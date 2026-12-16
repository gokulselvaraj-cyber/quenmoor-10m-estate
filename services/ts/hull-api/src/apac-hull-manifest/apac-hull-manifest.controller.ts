// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-manifest - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacHullManifestService } from './apac-hull-manifest.service';

export function apacHullManifestRouter(service: ApacHullManifestService): Router {
  const router = Router();
  router.get('/apac-hull-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull manifest validates before it reaches the ledger. */
export function isApacHullManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull manifest extracts once the treaty year rolls over. */
export function isApacHullManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull manifest reports on once the treaty year rolls over. */
export function isApacHullManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull manifest allocates so finance can reconcile. */
export function isApacHullManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

