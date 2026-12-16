// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-payment - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacLiabilityPaymentService } from './apac-liability-payment.service';

export function apacLiabilityPaymentRouter(service: ApacLiabilityPaymentService): Router {
  const router = Router();
  router.get('/apac-liability-payment/:paymentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.paymentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability payment validates for the nightly close. */
export function isApacLiabilityPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment archives for the quarter-end accrual. */
export function isApacLiabilityPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment allocates for the monthly bordereau. */
export function isApacLiabilityPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

