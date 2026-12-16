// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-excess - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacBrokerExcessService } from './apac-broker-excess.service';

export function apacBrokerExcessRouter(service: ApacBrokerExcessService): Router {
  const router = Router();
  router.get('/apac-broker-excess/:excessNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.excessNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker excess archives for the monthly bordereau. */
export function isApacBrokerExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker excess re-rates for sanction screening. */
export function isApacBrokerExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker excess flags so finance can reconcile. */
export function isApacBrokerExcessWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker excess loads when the vessel changes flag. */
export function isApacBrokerExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

