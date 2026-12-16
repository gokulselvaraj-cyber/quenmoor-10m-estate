// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-vessel - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaBrokerVesselService } from './emea-broker-vessel.service';

export function emeaBrokerVesselRouter(service: EmeaBrokerVesselService): Router {
  const router = Router();
  router.get('/emea-broker-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker vessel loads for the claims handler queue. */
export function isEmeaBrokerVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker vessel loads for the claims handler queue. */
export function isEmeaBrokerVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker vessel reverses for the quarter-end accrual. */
export function isEmeaBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel flags when the vessel changes flag. */
export function isEmeaBrokerVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel flags so finance can reconcile. */
export function isEmeaBrokerVesselWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker vessel re-rates ahead of the audit cut-off. */
export function isEmeaBrokerVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

