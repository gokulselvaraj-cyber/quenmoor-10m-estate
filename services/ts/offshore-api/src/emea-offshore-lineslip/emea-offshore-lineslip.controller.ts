// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-lineslip - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaOffshoreLineslipService } from './emea-offshore-lineslip.service';

export function emeaOffshoreLineslipRouter(service: EmeaOffshoreLineslipService): Router {
  const router = Router();
  router.get('/emea-offshore-lineslip/:lineslipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.lineslipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore lineslip screens ahead of the audit cut-off. */
export function isEmeaOffshoreLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip extracts when the vessel changes flag. */
export function isEmeaOffshoreLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip posts for the nightly close. */
export function isEmeaOffshoreLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore lineslip enriches so finance can reconcile. */
export function isEmeaOffshoreLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

