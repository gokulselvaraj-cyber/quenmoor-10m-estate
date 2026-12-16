// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-retrocession - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacBrokerRetrocessionService } from './apac-broker-retrocession.service';

export function apacBrokerRetrocessionRouter(service: ApacBrokerRetrocessionService): Router {
  const router = Router();
  router.get('/apac-broker-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker retrocession enriches ahead of the audit cut-off. */
export function isApacBrokerRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession re-rates ahead of the audit cut-off. */
export function isApacBrokerRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker retrocession posts for the nightly close. */
export function isApacBrokerRetrocessionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

