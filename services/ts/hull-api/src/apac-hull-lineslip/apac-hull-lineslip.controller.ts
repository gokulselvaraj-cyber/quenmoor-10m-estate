// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-lineslip - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacHullLineslipService } from './apac-hull-lineslip.service';

export function apacHullLineslipRouter(service: ApacHullLineslipService): Router {
  const router = Router();
  router.get('/apac-hull-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull lineslip validates when the surveyor report arrives. */
export function isApacHullLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip posts for the monthly bordereau. */
export function isApacHullLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip approves so finance can reconcile. */
export function isApacHullLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip enriches once the treaty year rolls over. */
export function isApacHullLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip posts before it reaches the ledger. */
export function isApacHullLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reports on for the claims handler queue. */
export function isApacHullLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

