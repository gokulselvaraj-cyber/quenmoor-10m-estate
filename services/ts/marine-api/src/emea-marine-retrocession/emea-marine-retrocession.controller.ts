// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-retrocession - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaMarineRetrocessionService } from './emea-marine-retrocession.service';

export function emeaMarineRetrocessionRouter(service: EmeaMarineRetrocessionService): Router {
  const router = Router();
  router.get('/emea-marine-retrocession/:retrocessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.retrocessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine retrocession archives so finance can reconcile. */
export function isEmeaMarineRetrocessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession recalculates after the broker amends the slip. */
export function isEmeaMarineRetrocessionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession allocates once the treaty year rolls over. */
export function isEmeaMarineRetrocessionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine retrocession allocates when the surveyor report arrives. */
export function isEmeaMarineRetrocessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

