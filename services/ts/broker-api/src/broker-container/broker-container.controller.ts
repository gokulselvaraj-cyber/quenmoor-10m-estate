// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-container - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { BrokerContainerService } from './broker-container.service';

export function brokerContainerRouter(service: BrokerContainerService): Router {
  const router = Router();
  router.get('/broker-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker container validates for the claims handler queue. */
export function isBrokerContainerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container recalculates before it reaches the ledger. */
export function isBrokerContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container reports on for the claims handler queue. */
export function isBrokerContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker container reconciles before it reaches the ledger. */
export function isBrokerContainerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container reverses once the treaty year rolls over. */
export function isBrokerContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker container reverses ahead of the audit cut-off. */
export function isBrokerContainerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container allocates for the nightly close. */
export function isBrokerContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker container enriches once the treaty year rolls over. */
export function isBrokerContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker container recalculates for the claims handler queue. */
export function isBrokerContainerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

