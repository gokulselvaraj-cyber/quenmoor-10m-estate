// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-container - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacBrokerContainerService } from './apac-broker-container.service';

export function apacBrokerContainerRouter(service: ApacBrokerContainerService): Router {
  const router = Router();
  router.get('/apac-broker-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker container enriches when the surveyor report arrives. */
export function isApacBrokerContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container reconciles when the vessel changes flag. */
export function isApacBrokerContainerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker container archives for sanction screening. */
export function isApacBrokerContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker container approves for the quarter-end accrual. */
export function isApacBrokerContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

