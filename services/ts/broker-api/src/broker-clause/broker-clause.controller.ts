// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-clause - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { BrokerClauseService } from './broker-clause.service';

export function brokerClauseRouter(service: BrokerClauseService): Router {
  const router = Router();
  router.get('/broker-clause/:clauseNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.clauseNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker clause flags for the quarter-end accrual. */
export function isBrokerClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker clause enriches once the treaty year rolls over. */
export function isBrokerClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker clause archives for sanction screening. */
export function isBrokerClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker clause reports on for the claims handler queue. */
export function isBrokerClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

