// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-salvage - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceSalvageService } from './emea-reinsurance-salvage.service';

export function emeaReinsuranceSalvageRouter(service: EmeaReinsuranceSalvageService): Router {
  const router = Router();
  router.get('/emea-reinsurance-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance salvage re-rates so finance can reconcile. */
export function isEmeaReinsuranceSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage re-rates so finance can reconcile. */
export function isEmeaReinsuranceSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage approves for the monthly bordereau. */
export function isEmeaReinsuranceSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance salvage reconciles for the monthly bordereau. */
export function isEmeaReinsuranceSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

