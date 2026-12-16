// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-payment - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacBrokerPaymentService } from './apac-broker-payment.service';

export function apacBrokerPaymentRouter(service: ApacBrokerPaymentService): Router {
  const router = Router();
  router.get('/apac-broker-payment/:paymentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.paymentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker payment screens when the vessel changes flag. */
export function isApacBrokerPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment recalculates for the nightly close. */
export function isApacBrokerPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads for the quarter-end accrual. */
export function isApacBrokerPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads after the broker amends the slip. */
export function isApacBrokerPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

