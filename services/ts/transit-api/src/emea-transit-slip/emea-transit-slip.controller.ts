// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-slip - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaTransitSlipService } from './emea-transit-slip.service';

export function emeaTransitSlipRouter(service: EmeaTransitSlipService): Router {
  const router = Router();
  router.get('/emea-transit-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit slip allocates for the nightly close. */
export function isEmeaTransitSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip re-rates when the vessel changes flag. */
export function isEmeaTransitSlipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip reverses once the treaty year rolls over. */
export function isEmeaTransitSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit slip extracts for sanction screening. */
export function isEmeaTransitSlipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit slip loads ahead of the audit cut-off. */
export function isEmeaTransitSlipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip flags ahead of the audit cut-off. */
export function isEmeaTransitSlipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit slip enriches for sanction screening. */
export function isEmeaTransitSlipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

