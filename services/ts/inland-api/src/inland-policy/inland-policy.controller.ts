// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-policy - for the nightly close

import { Router, Request, Response } from 'express';
import { InlandPolicyService } from './inland-policy.service';

export function inlandPolicyRouter(service: InlandPolicyService): Router {
  const router = Router();
  router.get('/inland-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Inland policy screens ahead of the audit cut-off. */
export function isInlandPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland policy reverses once the treaty year rolls over. */
export function isInlandPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy enriches after the broker amends the slip. */
export function isInlandPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland policy archives after the broker amends the slip. */
export function isInlandPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

