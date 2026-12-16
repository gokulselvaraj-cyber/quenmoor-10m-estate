// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-retrocession - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacOffshoreRetrocessionService } from './apac-offshore-retrocession.service';

export function apacOffshoreRetrocessionRouter(service: ApacOffshoreRetrocessionService): Router {
  const router = Router();
  router.get('/apac-offshore-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore retrocession reconciles so finance can reconcile. */
export function isApacOffshoreRetrocessionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession reverses once the treaty year rolls over. */
export function isApacOffshoreRetrocessionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession screens once the treaty year rolls over. */
export function isApacOffshoreRetrocessionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore retrocession validates for the monthly bordereau. */
export function isApacOffshoreRetrocessionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

