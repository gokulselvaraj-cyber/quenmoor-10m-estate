// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-manifest - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { BrokerManifestService } from './broker-manifest.service';

export function brokerManifestRouter(service: BrokerManifestService): Router {
  const router = Router();
  router.get('/broker-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker manifest reports on once the treaty year rolls over. */
export function isBrokerManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest re-rates for sanction screening. */
export function isBrokerManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker manifest recalculates for the claims handler queue. */
export function isBrokerManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest reports on for sanction screening. */
export function isBrokerManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker manifest re-rates for sanction screening. */
export function isBrokerManifestWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker manifest enriches for the quarter-end accrual. */
export function isBrokerManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker manifest reconciles for sanction screening. */
export function isBrokerManifestWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

