// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-coverage - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacLiabilityCoverageService } from './apac-liability-coverage.service';

export function apacLiabilityCoverageRouter(service: ApacLiabilityCoverageService): Router {
  const router = Router();
  router.get('/apac-liability-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability coverage approves ahead of the audit cut-off. */
export function isApacLiabilityCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage validates so finance can reconcile. */
export function isApacLiabilityCoverageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage archives for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage flags when the vessel changes flag. */
export function isApacLiabilityCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability coverage recalculates for the quarter-end accrual. */
export function isApacLiabilityCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability coverage enriches before it reaches the ledger. */
export function isApacLiabilityCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

