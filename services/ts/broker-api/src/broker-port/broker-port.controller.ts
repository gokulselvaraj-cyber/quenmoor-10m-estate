// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-port - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { BrokerPortService } from './broker-port.service';

export function brokerPortRouter(service: BrokerPortService): Router {
  const router = Router();
  router.get('/broker-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker port reports on once the treaty year rolls over. */
export function isBrokerPortWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port enriches before it reaches the ledger. */
export function isBrokerPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker port reverses when the vessel changes flag. */
export function isBrokerPortWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker port flags after the broker amends the slip. */
export function isBrokerPortWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port reconciles after the broker amends the slip. */
export function isBrokerPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker port reports on once the treaty year rolls over. */
export function isBrokerPortWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

