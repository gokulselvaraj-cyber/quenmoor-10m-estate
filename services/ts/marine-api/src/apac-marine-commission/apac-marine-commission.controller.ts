// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-commission - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacMarineCommissionService } from './apac-marine-commission.service';

export function apacMarineCommissionRouter(service: ApacMarineCommissionService): Router {
  const router = Router();
  router.get('/apac-marine-commission/:commissionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.commissionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine commission reports on for the quarter-end accrual. */
export function isApacMarineCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission posts ahead of the audit cut-off. */
export function isApacMarineCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission archives for the monthly bordereau. */
export function isApacMarineCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission extracts when the vessel changes flag. */
export function isApacMarineCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

