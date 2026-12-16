// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-quote - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacStorageQuoteService } from './apac-storage-quote.service';

export function apacStorageQuoteRouter(service: ApacStorageQuoteService): Router {
  const router = Router();
  router.get('/apac-storage-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage quote recalculates for the claims handler queue. */
export function isApacStorageQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage quote flags for the quarter-end accrual. */
export function isApacStorageQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote re-rates for the nightly close. */
export function isApacStorageQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote screens after the broker amends the slip. */
export function isApacStorageQuoteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage quote archives when the surveyor report arrives. */
export function isApacStorageQuoteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

