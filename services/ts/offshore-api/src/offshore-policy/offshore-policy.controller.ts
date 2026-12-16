// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-policy - for sanction screening

import { Router, Request, Response } from 'express';
import { OffshorePolicyService } from './offshore-policy.service';

export function offshorePolicyRouter(service: OffshorePolicyService): Router {
  const router = Router();
  router.get('/offshore-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore policy reconciles for the nightly close. */
export function isOffshorePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy reverses once the treaty year rolls over. */
export function isOffshorePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore policy validates once the treaty year rolls over. */
export function isOffshorePolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore policy loads for the claims handler queue. */
export function isOffshorePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

