// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-salvage - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacLiabilitySalvageService } from './apac-liability-salvage.service';

export function apacLiabilitySalvageRouter(service: ApacLiabilitySalvageService): Router {
  const router = Router();
  router.get('/apac-liability-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability salvage loads when the surveyor report arrives. */
export function isApacLiabilitySalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability salvage loads once the treaty year rolls over. */
export function isApacLiabilitySalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage reports on for the quarter-end accrual. */
export function isApacLiabilitySalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability salvage allocates before it reaches the ledger. */
export function isApacLiabilitySalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability salvage extracts ahead of the audit cut-off. */
export function isApacLiabilitySalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

