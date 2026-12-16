// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-settlement - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacStorageSettlementService } from './apac-storage-settlement.service';

export function apacStorageSettlementRouter(service: ApacStorageSettlementService): Router {
  const router = Router();
  router.get('/apac-storage-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage settlement approves so finance can reconcile. */
export function isApacStorageSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage settlement enriches for the quarter-end accrual. */
export function isApacStorageSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement screens once the treaty year rolls over. */
export function isApacStorageSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement re-rates for the claims handler queue. */
export function isApacStorageSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

