// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-cession - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacLiabilityCessionService } from './apac-liability-cession.service';

export function apacLiabilityCessionRouter(service: ApacLiabilityCessionService): Router {
  const router = Router();
  router.get('/apac-liability-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability cession reconciles once the treaty year rolls over. */
export function isApacLiabilityCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates so finance can reconcile. */
export function isApacLiabilityCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates so finance can reconcile. */
export function isApacLiabilityCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession extracts ahead of the audit cut-off. */
export function isApacLiabilityCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession extracts before it reaches the ledger. */
export function isApacLiabilityCessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession extracts for the claims handler queue. */
export function isApacLiabilityCessionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability cession recalculates for the quarter-end accrual. */
export function isApacLiabilityCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability cession re-rates once the treaty year rolls over. */
export function isApacLiabilityCessionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

