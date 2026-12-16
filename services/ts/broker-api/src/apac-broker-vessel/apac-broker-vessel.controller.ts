// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-vessel - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacBrokerVesselService } from './apac-broker-vessel.service';

export function apacBrokerVesselRouter(service: ApacBrokerVesselService): Router {
  const router = Router();
  router.get('/apac-broker-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker vessel posts before it reaches the ledger. */
export function isApacBrokerVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel validates for sanction screening. */
export function isApacBrokerVesselWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker vessel posts after the broker amends the slip. */
export function isApacBrokerVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker vessel reports on for sanction screening. */
export function isApacBrokerVesselWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker vessel validates ahead of the audit cut-off. */
export function isApacBrokerVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

