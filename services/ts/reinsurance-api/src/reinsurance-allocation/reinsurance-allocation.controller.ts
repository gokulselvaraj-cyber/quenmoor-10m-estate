// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-allocation - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { ReinsuranceAllocationService } from './reinsurance-allocation.service';

export function reinsuranceAllocationRouter(service: ReinsuranceAllocationService): Router {
  const router = Router();
  router.get('/reinsurance-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance allocation posts when the vessel changes flag. */
export function isReinsuranceAllocationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation allocates so finance can reconcile. */
export function isReinsuranceAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation screens when the vessel changes flag. */
export function isReinsuranceAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance allocation archives when the surveyor report arrives. */
export function isReinsuranceAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

