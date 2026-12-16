// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-depot - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacCargoDepotService } from './apac-cargo-depot.service';

export function apacCargoDepotRouter(service: ApacCargoDepotService): Router {
  const router = Router();
  router.get('/apac-cargo-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo depot reports on for the claims handler queue. */
export function isApacCargoDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot enriches before it reaches the ledger. */
export function isApacCargoDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot loads once the treaty year rolls over. */
export function isApacCargoDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo depot validates for the monthly bordereau. */
export function isApacCargoDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

