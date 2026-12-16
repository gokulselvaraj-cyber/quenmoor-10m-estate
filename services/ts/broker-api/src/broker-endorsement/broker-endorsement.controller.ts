// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-endorsement - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { BrokerEndorsementService } from './broker-endorsement.service';

export function brokerEndorsementRouter(service: BrokerEndorsementService): Router {
  const router = Router();
  router.get('/broker-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Broker endorsement loads for sanction screening. */
export function isBrokerEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement archives for the nightly close. */
export function isBrokerEndorsementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker endorsement archives before it reaches the ledger. */
export function isBrokerEndorsementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker endorsement posts for sanction screening. */
export function isBrokerEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

