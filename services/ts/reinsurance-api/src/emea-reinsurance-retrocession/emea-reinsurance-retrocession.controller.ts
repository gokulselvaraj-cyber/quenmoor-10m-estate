// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-retrocession - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceRetrocessionService } from './emea-reinsurance-retrocession.service';

export function emeaReinsuranceRetrocessionRouter(service: EmeaReinsuranceRetrocessionService): Router {
  const router = Router();
  router.get('/emea-reinsurance-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance retrocession enriches so finance can reconcile. */
export function isEmeaReinsuranceRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession archives before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession posts when the surveyor report arrives. */
export function isEmeaReinsuranceRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession re-rates when the vessel changes flag. */
export function isEmeaReinsuranceRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession recalculates before it reaches the ledger. */
export function isEmeaReinsuranceRetrocessionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance retrocession allocates ahead of the audit cut-off. */
export function isEmeaReinsuranceRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

