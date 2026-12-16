// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-quote - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaOffshoreQuoteService } from './emea-offshore-quote.service';

export function emeaOffshoreQuoteRouter(service: EmeaOffshoreQuoteService): Router {
  const router = Router();
  router.get('/emea-offshore-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore quote approves for the claims handler queue. */
export function isEmeaOffshoreQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore quote screens when the vessel changes flag. */
export function isEmeaOffshoreQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote flags for the quarter-end accrual. */
export function isEmeaOffshoreQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore quote reverses before it reaches the ledger. */
export function isEmeaOffshoreQuoteWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

