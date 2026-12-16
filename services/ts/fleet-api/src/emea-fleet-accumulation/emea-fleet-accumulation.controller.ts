// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-accumulation - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaFleetAccumulationService } from './emea-fleet-accumulation.service';

export function emeaFleetAccumulationRouter(service: EmeaFleetAccumulationService): Router {
  const router = Router();
  router.get('/emea-fleet-accumulation/:accumulationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.accumulationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet accumulation allocates when the vessel changes flag. */
export function isEmeaFleetAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation enriches before it reaches the ledger. */
export function isEmeaFleetAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation reports on for the monthly bordereau. */
export function isEmeaFleetAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation approves for the nightly close. */
export function isEmeaFleetAccumulationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation enriches for the claims handler queue. */
export function isEmeaFleetAccumulationWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet accumulation loads before it reaches the ledger. */
export function isEmeaFleetAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

