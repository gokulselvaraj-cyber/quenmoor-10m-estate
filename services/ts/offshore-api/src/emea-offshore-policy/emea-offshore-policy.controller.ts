// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-policy - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaOffshorePolicyService } from './emea-offshore-policy.service';

export function emeaOffshorePolicyRouter(service: EmeaOffshorePolicyService): Router {
  const router = Router();
  router.get('/emea-offshore-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore policy enriches ahead of the audit cut-off. */
export function isEmeaOffshorePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy archives when the vessel changes flag. */
export function isEmeaOffshorePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore policy flags so finance can reconcile. */
export function isEmeaOffshorePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

