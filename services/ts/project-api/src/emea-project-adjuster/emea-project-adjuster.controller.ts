// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-adjuster - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaProjectAdjusterService } from './emea-project-adjuster.service';

export function emeaProjectAdjusterRouter(service: EmeaProjectAdjusterService): Router {
  const router = Router();
  router.get('/emea-project-adjuster/:adjusterNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.adjusterNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project adjuster loads once the treaty year rolls over. */
export function isEmeaProjectAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project adjuster re-rates when the surveyor report arrives. */
export function isEmeaProjectAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project adjuster loads for the nightly close. */
export function isEmeaProjectAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

