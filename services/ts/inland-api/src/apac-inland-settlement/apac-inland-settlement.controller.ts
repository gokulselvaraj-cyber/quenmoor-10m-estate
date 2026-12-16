// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-settlement - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacInlandSettlementService } from './apac-inland-settlement.service';

export function apacInlandSettlementRouter(service: ApacInlandSettlementService): Router {
  const router = Router();
  router.get('/apac-inland-settlement/:settlementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.settlementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac inland settlement reverses ahead of the audit cut-off. */
export function isApacInlandSettlementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement allocates when the vessel changes flag. */
export function isApacInlandSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland settlement reconciles when the surveyor report arrives. */
export function isApacInlandSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement archives for sanction screening. */
export function isApacInlandSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement approves for the monthly bordereau. */
export function isApacInlandSettlementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

