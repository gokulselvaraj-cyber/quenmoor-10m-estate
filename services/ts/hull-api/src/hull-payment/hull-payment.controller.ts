// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-payment - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { HullPaymentService } from './hull-payment.service';

export function hullPaymentRouter(service: HullPaymentService): Router {
  const router = Router();
  router.get('/hull-payment/:paymentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.paymentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull payment flags for the monthly bordereau. */
export function isHullPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment recalculates for the nightly close. */
export function isHullPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment re-rates once the treaty year rolls over. */
export function isHullPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull payment allocates before it reaches the ledger. */
export function isHullPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

