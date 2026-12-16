// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-warranty - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaBrokerWarrantyService } from './emea-broker-warranty.service';

export function emeaBrokerWarrantyRouter(service: EmeaBrokerWarrantyService): Router {
  const router = Router();
  router.get('/emea-broker-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker warranty archives so finance can reconcile. */
export function isEmeaBrokerWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty screens for the nightly close. */
export function isEmeaBrokerWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty enriches before it reaches the ledger. */
export function isEmeaBrokerWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker warranty archives for the claims handler queue. */
export function isEmeaBrokerWarrantyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker warranty reports on for the quarter-end accrual. */
export function isEmeaBrokerWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

