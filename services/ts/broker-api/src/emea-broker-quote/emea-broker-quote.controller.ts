// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-quote - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaBrokerQuoteService } from './emea-broker-quote.service';

export function emeaBrokerQuoteRouter(service: EmeaBrokerQuoteService): Router {
  const router = Router();
  router.get('/emea-broker-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker quote recalculates ahead of the audit cut-off. */
export function isEmeaBrokerQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote screens for the nightly close. */
export function isEmeaBrokerQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote allocates after the broker amends the slip. */
export function isEmeaBrokerQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker quote re-rates for sanction screening. */
export function isEmeaBrokerQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker quote approves before it reaches the ledger. */
export function isEmeaBrokerQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker quote flags after the broker amends the slip. */
export function isEmeaBrokerQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

