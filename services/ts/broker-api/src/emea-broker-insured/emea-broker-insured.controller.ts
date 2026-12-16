// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-insured - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaBrokerInsuredService } from './emea-broker-insured.service';

export function emeaBrokerInsuredRouter(service: EmeaBrokerInsuredService): Router {
  const router = Router();
  router.get('/emea-broker-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker insured allocates for the monthly bordereau. */
export function isEmeaBrokerInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured validates after the broker amends the slip. */
export function isEmeaBrokerInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker insured recalculates for the quarter-end accrual. */
export function isEmeaBrokerInsuredWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker insured loads when the vessel changes flag. */
export function isEmeaBrokerInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

