// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-quote - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaCargoQuoteService } from './emea-cargo-quote.service';

export function emeaCargoQuoteRouter(service: EmeaCargoQuoteService): Router {
  const router = Router();
  router.get('/emea-cargo-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo quote enriches before it reaches the ledger. */
export function isEmeaCargoQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote enriches when the surveyor report arrives. */
export function isEmeaCargoQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo quote screens when the surveyor report arrives. */
export function isEmeaCargoQuoteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo quote flags for the claims handler queue. */
export function isEmeaCargoQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo quote archives for sanction screening. */
export function isEmeaCargoQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

