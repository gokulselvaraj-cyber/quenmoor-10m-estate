// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-vessel - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { BrokerVesselService } from './broker-vessel.service';

export function brokerVesselRouter(service: BrokerVesselService): Router {
  const router = Router();
  router.get('/broker-vessel/:vesselNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.vesselNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker vessel allocates after the broker amends the slip. */
export function isBrokerVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel reconciles for the nightly close. */
export function isBrokerVesselWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel reverses before it reaches the ledger. */
export function isBrokerVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker vessel approves for the nightly close. */
export function isBrokerVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

