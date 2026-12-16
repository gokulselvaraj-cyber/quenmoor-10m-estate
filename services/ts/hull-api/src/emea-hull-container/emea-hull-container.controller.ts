// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-container - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaHullContainerService } from './emea-hull-container.service';

export function emeaHullContainerRouter(service: EmeaHullContainerService): Router {
  const router = Router();
  router.get('/emea-hull-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull container enriches once the treaty year rolls over. */
export function isEmeaHullContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull container flags when the surveyor report arrives. */
export function isEmeaHullContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull container reverses before it reaches the ledger. */
export function isEmeaHullContainerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

