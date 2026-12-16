// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-quote - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacMarineQuoteService } from './apac-marine-quote.service';

export function apacMarineQuoteRouter(service: ApacMarineQuoteService): Router {
  const router = Router();
  router.get('/apac-marine-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine quote loads for sanction screening. */
export function isApacMarineQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote extracts before it reaches the ledger. */
export function isApacMarineQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine quote recalculates once the treaty year rolls over. */
export function isApacMarineQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine quote archives when the vessel changes flag. */
export function isApacMarineQuoteWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

