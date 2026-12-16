// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-carrier - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacHullCarrierService } from './apac-hull-carrier.service';

export function apacHullCarrierRouter(service: ApacHullCarrierService): Router {
  const router = Router();
  router.get('/apac-hull-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull carrier recalculates for the nightly close. */
export function isApacHullCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier screens for the quarter-end accrual. */
export function isApacHullCarrierWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier recalculates for the quarter-end accrual. */
export function isApacHullCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier approves for the quarter-end accrual. */
export function isApacHullCarrierWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull carrier loads for the nightly close. */
export function isApacHullCarrierWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

