// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-cession - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaBrokerCessionService } from './emea-broker-cession.service';

export function emeaBrokerCessionRouter(service: EmeaBrokerCessionService): Router {
  const router = Router();
  router.get('/emea-broker-cession/:cessionNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.cessionNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker cession enriches when the vessel changes flag. */
export function isEmeaBrokerCessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession archives for the nightly close. */
export function isEmeaBrokerCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession approves when the surveyor report arrives. */
export function isEmeaBrokerCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker cession re-rates when the vessel changes flag. */
export function isEmeaBrokerCessionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker cession archives for sanction screening. */
export function isEmeaBrokerCessionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

