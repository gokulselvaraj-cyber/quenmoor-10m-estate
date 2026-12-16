// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-retrocession - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaProjectRetrocessionService } from './emea-project-retrocession.service';

export function emeaProjectRetrocessionRouter(service: EmeaProjectRetrocessionService): Router {
  const router = Router();
  router.get('/emea-project-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea project retrocession reconciles when the surveyor report arrives. */
export function isEmeaProjectRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession screens after the broker amends the slip. */
export function isEmeaProjectRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession allocates ahead of the audit cut-off. */
export function isEmeaProjectRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project retrocession flags for the quarter-end accrual. */
export function isEmeaProjectRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project retrocession enriches after the broker amends the slip. */
export function isEmeaProjectRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project retrocession re-rates for the claims handler queue. */
export function isEmeaProjectRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

