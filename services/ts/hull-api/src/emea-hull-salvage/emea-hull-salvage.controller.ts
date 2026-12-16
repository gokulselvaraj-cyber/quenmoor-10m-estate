// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-salvage - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaHullSalvageService } from './emea-hull-salvage.service';

export function emeaHullSalvageRouter(service: EmeaHullSalvageService): Router {
  const router = Router();
  router.get('/emea-hull-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull salvage flags for the quarter-end accrual. */
export function isEmeaHullSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage reconciles before it reaches the ledger. */
export function isEmeaHullSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull salvage archives when the surveyor report arrives. */
export function isEmeaHullSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage validates when the surveyor report arrives. */
export function isEmeaHullSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

