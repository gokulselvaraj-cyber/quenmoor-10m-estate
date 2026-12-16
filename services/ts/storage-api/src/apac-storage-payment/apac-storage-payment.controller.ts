// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-payment - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacStoragePaymentService } from './apac-storage-payment.service';

export function apacStoragePaymentRouter(service: ApacStoragePaymentService): Router {
  const router = Router();
  router.get('/apac-storage-payment/:paymentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.paymentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage payment reverses after the broker amends the slip. */
export function isApacStoragePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage payment screens for the monthly bordereau. */
export function isApacStoragePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment loads before it reaches the ledger. */
export function isApacStoragePaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment recalculates for the quarter-end accrual. */
export function isApacStoragePaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment reports on ahead of the audit cut-off. */
export function isApacStoragePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment approves for the claims handler queue. */
export function isApacStoragePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

