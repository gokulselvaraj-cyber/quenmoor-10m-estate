// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-slip - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacReinsuranceSlipService } from './apac-reinsurance-slip.service';

export function apacReinsuranceSlipRouter(service: ApacReinsuranceSlipService): Router {
  const router = Router();
  router.get('/apac-reinsurance-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance slip posts for the nightly close. */
export function isApacReinsuranceSlipWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip posts so finance can reconcile. */
export function isApacReinsuranceSlipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip approves for the quarter-end accrual. */
export function isApacReinsuranceSlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip validates ahead of the audit cut-off. */
export function isApacReinsuranceSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance slip enriches when the surveyor report arrives. */
export function isApacReinsuranceSlipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

