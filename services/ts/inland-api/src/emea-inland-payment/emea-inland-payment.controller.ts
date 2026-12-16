// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-payment - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaInlandPaymentService } from './emea-inland-payment.service';

export function emeaInlandPaymentRouter(service: EmeaInlandPaymentService): Router {
  const router = Router();
  router.get('/emea-inland-payment/:paymentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.paymentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland payment extracts after the broker amends the slip. */
export function isEmeaInlandPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment approves for the claims handler queue. */
export function isEmeaInlandPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment re-rates when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

