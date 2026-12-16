// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-carrier - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacBrokerCarrierService } from './apac-broker-carrier.service';

export function apacBrokerCarrierRouter(service: ApacBrokerCarrierService): Router {
  const router = Router();
  router.get('/apac-broker-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker carrier reverses once the treaty year rolls over. */
export function isApacBrokerCarrierWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier approves when the vessel changes flag. */
export function isApacBrokerCarrierWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker carrier extracts when the vessel changes flag. */
export function isApacBrokerCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker carrier reverses so finance can reconcile. */
export function isApacBrokerCarrierWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

