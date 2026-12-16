// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-quote - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacHullQuoteService } from './apac-hull-quote.service';

export function apacHullQuoteRouter(service: ApacHullQuoteService): Router {
  const router = Router();
  router.get('/apac-hull-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull quote enriches after the broker amends the slip. */
export function isApacHullQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote approves so finance can reconcile. */
export function isApacHullQuoteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote flags so finance can reconcile. */
export function isApacHullQuoteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull quote posts when the vessel changes flag. */
export function isApacHullQuoteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull quote validates after the broker amends the slip. */
export function isApacHullQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

