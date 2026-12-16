// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-quote - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaFleetQuoteService } from './emea-fleet-quote.service';

export function emeaFleetQuoteRouter(service: EmeaFleetQuoteService): Router {
  const router = Router();
  router.get('/emea-fleet-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet quote enriches after the broker amends the slip. */
export function isEmeaFleetQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote flags once the treaty year rolls over. */
export function isEmeaFleetQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet quote reports on so finance can reconcile. */
export function isEmeaFleetQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet quote archives for the claims handler queue. */
export function isEmeaFleetQuoteWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote approves before it reaches the ledger. */
export function isEmeaFleetQuoteWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet quote screens for sanction screening. */
export function isEmeaFleetQuoteWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

