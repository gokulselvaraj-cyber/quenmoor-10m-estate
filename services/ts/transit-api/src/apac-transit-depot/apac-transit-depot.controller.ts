// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-depot - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacTransitDepotService } from './apac-transit-depot.service';

export function apacTransitDepotRouter(service: ApacTransitDepotService): Router {
  const router = Router();
  router.get('/apac-transit-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac transit depot flags once the treaty year rolls over. */
export function isApacTransitDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot allocates ahead of the audit cut-off. */
export function isApacTransitDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot loads before it reaches the ledger. */
export function isApacTransitDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit depot allocates so finance can reconcile. */
export function isApacTransitDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit depot reports on for the claims handler queue. */
export function isApacTransitDepotWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

