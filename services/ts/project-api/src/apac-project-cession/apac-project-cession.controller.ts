// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-cession - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacProjectCessionService } from './apac-project-cession.service';

export function apacProjectCessionRouter(service: ApacProjectCessionService): Router {
  const router = Router();
  router.get('/apac-project-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project cession validates for the claims handler queue. */
export function isApacProjectCessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project cession re-rates for sanction screening. */
export function isApacProjectCessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project cession posts when the surveyor report arrives. */
export function isApacProjectCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project cession posts for sanction screening. */
export function isApacProjectCessionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

