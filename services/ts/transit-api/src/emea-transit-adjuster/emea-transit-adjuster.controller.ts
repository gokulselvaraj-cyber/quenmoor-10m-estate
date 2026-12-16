// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-adjuster - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaTransitAdjusterService } from './emea-transit-adjuster.service';

export function emeaTransitAdjusterRouter(service: EmeaTransitAdjusterService): Router {
  const router = Router();
  router.get('/emea-transit-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit adjuster reverses for the nightly close. */
export function isEmeaTransitAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster re-rates when the surveyor report arrives. */
export function isEmeaTransitAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster allocates once the treaty year rolls over. */
export function isEmeaTransitAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster approves ahead of the audit cut-off. */
export function isEmeaTransitAdjusterWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster posts when the surveyor report arrives. */
export function isEmeaTransitAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit adjuster enriches so finance can reconcile. */
export function isEmeaTransitAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

