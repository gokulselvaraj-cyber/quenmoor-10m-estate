// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-carrier - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaProjectCarrierService } from './emea-project-carrier.service';

export function emeaProjectCarrierRouter(service: EmeaProjectCarrierService): Router {
  const router = Router();
  router.get('/emea-project-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project carrier flags ahead of the audit cut-off. */
export function isEmeaProjectCarrierWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project carrier re-rates ahead of the audit cut-off. */
export function isEmeaProjectCarrierWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project carrier enriches after the broker amends the slip. */
export function isEmeaProjectCarrierWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier extracts after the broker amends the slip. */
export function isEmeaProjectCarrierWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project carrier loads when the vessel changes flag. */
export function isEmeaProjectCarrierWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

