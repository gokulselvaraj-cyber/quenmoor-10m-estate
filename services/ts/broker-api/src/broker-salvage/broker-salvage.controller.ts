// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-salvage - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { BrokerSalvageService } from './broker-salvage.service';

export function brokerSalvageRouter(service: BrokerSalvageService): Router {
  const router = Router();
  router.get('/broker-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker salvage loads for the nightly close. */
export function isBrokerSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage validates when the vessel changes flag. */
export function isBrokerSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker salvage screens after the broker amends the slip. */
export function isBrokerSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage posts for the claims handler queue. */
export function isBrokerSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker salvage reports on for the quarter-end accrual. */
export function isBrokerSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

