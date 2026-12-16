// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-slip - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacProjectSlipService } from './apac-project-slip.service';

export function apacProjectSlipRouter(service: ApacProjectSlipService): Router {
  const router = Router();
  router.get('/apac-project-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project slip flags for the quarter-end accrual. */
export function isApacProjectSlipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip reconciles for the claims handler queue. */
export function isApacProjectSlipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip reverses once the treaty year rolls over. */
export function isApacProjectSlipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip enriches for the monthly bordereau. */
export function isApacProjectSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip approves when the surveyor report arrives. */
export function isApacProjectSlipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip recalculates before it reaches the ledger. */
export function isApacProjectSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project slip archives before it reaches the ledger. */
export function isApacProjectSlipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project slip re-rates for the nightly close. */
export function isApacProjectSlipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

