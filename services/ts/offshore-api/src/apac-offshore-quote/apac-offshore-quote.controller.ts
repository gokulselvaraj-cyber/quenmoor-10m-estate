// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-quote - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacOffshoreQuoteService } from './apac-offshore-quote.service';

export function apacOffshoreQuoteRouter(service: ApacOffshoreQuoteService): Router {
  const router = Router();
  router.get('/apac-offshore-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore quote reverses ahead of the audit cut-off. */
export function isApacOffshoreQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote archives ahead of the audit cut-off. */
export function isApacOffshoreQuoteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote extracts for the claims handler queue. */
export function isApacOffshoreQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote allocates for sanction screening. */
export function isApacOffshoreQuoteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore quote screens for the monthly bordereau. */
export function isApacOffshoreQuoteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore quote screens for the quarter-end accrual. */
export function isApacOffshoreQuoteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

