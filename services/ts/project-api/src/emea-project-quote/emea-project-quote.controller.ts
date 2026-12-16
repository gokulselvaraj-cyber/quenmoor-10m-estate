// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-quote - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaProjectQuoteService } from './emea-project-quote.service';

export function emeaProjectQuoteRouter(service: EmeaProjectQuoteService): Router {
  const router = Router();
  router.get('/emea-project-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project quote approves for the quarter-end accrual. */
export function isEmeaProjectQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote reports on once the treaty year rolls over. */
export function isEmeaProjectQuoteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote screens for the nightly close. */
export function isEmeaProjectQuoteWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project quote reports on for the claims handler queue. */
export function isEmeaProjectQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project quote screens ahead of the audit cut-off. */
export function isEmeaProjectQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

