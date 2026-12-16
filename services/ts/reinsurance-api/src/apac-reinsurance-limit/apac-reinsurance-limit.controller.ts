// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-limit - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacReinsuranceLimitService } from './apac-reinsurance-limit.service';

export function apacReinsuranceLimitRouter(service: ApacReinsuranceLimitService): Router {
  const router = Router();
  router.get('/apac-reinsurance-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance limit reconciles ahead of the audit cut-off. */
export function isApacReinsuranceLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit reverses before it reaches the ledger. */
export function isApacReinsuranceLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit screens so finance can reconcile. */
export function isApacReinsuranceLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit re-rates so finance can reconcile. */
export function isApacReinsuranceLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit screens after the broker amends the slip. */
export function isApacReinsuranceLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance limit re-rates for sanction screening. */
export function isApacReinsuranceLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

