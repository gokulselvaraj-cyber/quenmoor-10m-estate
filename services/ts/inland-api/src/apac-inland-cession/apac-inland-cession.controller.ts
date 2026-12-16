// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-cession - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ApacInlandCessionService } from './apac-inland-cession.service';

export function apacInlandCessionRouter(service: ApacInlandCessionService): Router {
  const router = Router();
  router.get('/apac-inland-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland cession screens for the quarter-end accrual. */
export function isApacInlandCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland cession validates once the treaty year rolls over. */
export function isApacInlandCessionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cession reconciles when the surveyor report arrives. */
export function isApacInlandCessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland cession posts for sanction screening. */
export function isApacInlandCessionWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

