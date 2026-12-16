// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-reserve - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { BrokerReserveService } from './broker-reserve.service';

export function brokerReserveRouter(service: BrokerReserveService): Router {
  const router = Router();
  router.get('/broker-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker reserve loads ahead of the audit cut-off. */
export function isBrokerReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve validates ahead of the audit cut-off. */
export function isBrokerReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve re-rates for the monthly bordereau. */
export function isBrokerReserveWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker reserve allocates after the broker amends the slip. */
export function isBrokerReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve reports on for the nightly close. */
export function isBrokerReserveWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker reserve screens after the broker amends the slip. */
export function isBrokerReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker reserve flags for sanction screening. */
export function isBrokerReserveWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

