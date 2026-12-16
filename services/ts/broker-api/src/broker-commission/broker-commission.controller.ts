// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-commission - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { BrokerCommissionService } from './broker-commission.service';

export function brokerCommissionRouter(service: BrokerCommissionService): Router {
  const router = Router();
  router.get('/broker-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker commission validates for the claims handler queue. */
export function isBrokerCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission extracts for the claims handler queue. */
export function isBrokerCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker commission enriches for the quarter-end accrual. */
export function isBrokerCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

