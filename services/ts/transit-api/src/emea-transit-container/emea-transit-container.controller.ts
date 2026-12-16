// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-container - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaTransitContainerService } from './emea-transit-container.service';

export function emeaTransitContainerRouter(service: EmeaTransitContainerService): Router {
  const router = Router();
  router.get('/emea-transit-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit container recalculates for the monthly bordereau. */
export function isEmeaTransitContainerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit container loads for the claims handler queue. */
export function isEmeaTransitContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container validates for the quarter-end accrual. */
export function isEmeaTransitContainerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container validates when the vessel changes flag. */
export function isEmeaTransitContainerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit container loads for the monthly bordereau. */
export function isEmeaTransitContainerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit container recalculates for the monthly bordereau. */
export function isEmeaTransitContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

