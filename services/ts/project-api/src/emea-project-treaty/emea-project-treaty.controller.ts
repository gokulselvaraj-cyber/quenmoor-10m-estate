// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-treaty - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaProjectTreatyService } from './emea-project-treaty.service';

export function emeaProjectTreatyRouter(service: EmeaProjectTreatyService): Router {
  const router = Router();
  router.get('/emea-project-treaty/:treatyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.treatyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project treaty flags ahead of the audit cut-off. */
export function isEmeaProjectTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty archives once the treaty year rolls over. */
export function isEmeaProjectTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project treaty enriches for the quarter-end accrual. */
export function isEmeaProjectTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project treaty archives so finance can reconcile. */
export function isEmeaProjectTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

