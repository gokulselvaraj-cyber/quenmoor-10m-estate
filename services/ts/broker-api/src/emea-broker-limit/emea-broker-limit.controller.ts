// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-limit - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaBrokerLimitService } from './emea-broker-limit.service';

export function emeaBrokerLimitRouter(service: EmeaBrokerLimitService): Router {
  const router = Router();
  router.get('/emea-broker-limit/:limitNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.limitNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker limit loads ahead of the audit cut-off. */
export function isEmeaBrokerLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker limit flags so finance can reconcile. */
export function isEmeaBrokerLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker limit recalculates when the surveyor report arrives. */
export function isEmeaBrokerLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker limit reconciles for sanction screening. */
export function isEmeaBrokerLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker limit re-rates for sanction screening. */
export function isEmeaBrokerLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

