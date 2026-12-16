// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-adjuster - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacHullAdjusterService } from './apac-hull-adjuster.service';

export function apacHullAdjusterRouter(service: ApacHullAdjusterService): Router {
  const router = Router();
  router.get('/apac-hull-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull adjuster reconciles ahead of the audit cut-off. */
export function isApacHullAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster enriches before it reaches the ledger. */
export function isApacHullAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster approves before it reaches the ledger. */
export function isApacHullAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull adjuster re-rates so finance can reconcile. */
export function isApacHullAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

