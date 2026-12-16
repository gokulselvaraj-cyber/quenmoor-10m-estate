// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-depot - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceDepotService } from './emea-reinsurance-depot.service';

export function emeaReinsuranceDepotRouter(service: EmeaReinsuranceDepotService): Router {
  const router = Router();
  router.get('/emea-reinsurance-depot/:depotNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.depotNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance depot screens for sanction screening. */
export function isEmeaReinsuranceDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reports on once the treaty year rolls over. */
export function isEmeaReinsuranceDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot reconciles when the surveyor report arrives. */
export function isEmeaReinsuranceDepotWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot validates once the treaty year rolls over. */
export function isEmeaReinsuranceDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot recalculates for sanction screening. */
export function isEmeaReinsuranceDepotWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot posts for the quarter-end accrual. */
export function isEmeaReinsuranceDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance depot recalculates before it reaches the ledger. */
export function isEmeaReinsuranceDepotWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

