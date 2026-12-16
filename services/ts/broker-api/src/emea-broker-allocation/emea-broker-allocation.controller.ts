// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-allocation - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaBrokerAllocationService } from './emea-broker-allocation.service';

export function emeaBrokerAllocationRouter(service: EmeaBrokerAllocationService): Router {
  const router = Router();
  router.get('/emea-broker-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker allocation re-rates once the treaty year rolls over. */
export function isEmeaBrokerAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker allocation validates when the surveyor report arrives. */
export function isEmeaBrokerAllocationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker allocation posts for sanction screening. */
export function isEmeaBrokerAllocationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker allocation validates when the vessel changes flag. */
export function isEmeaBrokerAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

