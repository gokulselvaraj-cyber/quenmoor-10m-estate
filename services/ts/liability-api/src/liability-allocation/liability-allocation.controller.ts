// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-allocation - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { LiabilityAllocationService } from './liability-allocation.service';

export function liabilityAllocationRouter(service: LiabilityAllocationService): Router {
  const router = Router();
  router.get('/liability-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability allocation reverses for the claims handler queue. */
export function isLiabilityAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability allocation posts ahead of the audit cut-off. */
export function isLiabilityAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation reports on once the treaty year rolls over. */
export function isLiabilityAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability allocation re-rates for sanction screening. */
export function isLiabilityAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

