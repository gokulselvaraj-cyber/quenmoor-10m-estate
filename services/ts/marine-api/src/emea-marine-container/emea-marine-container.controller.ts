// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-container - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaMarineContainerService } from './emea-marine-container.service';

export function emeaMarineContainerRouter(service: EmeaMarineContainerService): Router {
  const router = Router();
  router.get('/emea-marine-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine container flags once the treaty year rolls over. */
export function isEmeaMarineContainerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine container allocates when the surveyor report arrives. */
export function isEmeaMarineContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine container extracts for the claims handler queue. */
export function isEmeaMarineContainerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container reverses for the claims handler queue. */
export function isEmeaMarineContainerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container posts so finance can reconcile. */
export function isEmeaMarineContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container approves for the quarter-end accrual. */
export function isEmeaMarineContainerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine container recalculates once the treaty year rolls over. */
export function isEmeaMarineContainerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

