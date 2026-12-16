// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-port - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ReinsurancePortService } from './reinsurance-port.service';

export function reinsurancePortRouter(service: ReinsurancePortService): Router {
  const router = Router();
  router.get('/reinsurance-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance port approves for the monthly bordereau. */
export function isReinsurancePortWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance port reports on when the surveyor report arrives. */
export function isReinsurancePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance port enriches after the broker amends the slip. */
export function isReinsurancePortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance port recalculates for the quarter-end accrual. */
export function isReinsurancePortWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

