// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-binder - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacBrokerBinderService } from './apac-broker-binder.service';

export function apacBrokerBinderRouter(service: ApacBrokerBinderService): Router {
  const router = Router();
  router.get('/apac-broker-binder/:binderNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.binderNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker binder extracts when the vessel changes flag. */
export function isApacBrokerBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker binder posts ahead of the audit cut-off. */
export function isApacBrokerBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder validates once the treaty year rolls over. */
export function isApacBrokerBinderWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder screens once the treaty year rolls over. */
export function isApacBrokerBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker binder screens once the treaty year rolls over. */
export function isApacBrokerBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker binder allocates once the treaty year rolls over. */
export function isApacBrokerBinderWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

