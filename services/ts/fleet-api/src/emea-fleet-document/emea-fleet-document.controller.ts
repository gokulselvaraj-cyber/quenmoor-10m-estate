// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-document - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaFleetDocumentService } from './emea-fleet-document.service';

export function emeaFleetDocumentRouter(service: EmeaFleetDocumentService): Router {
  const router = Router();
  router.get('/emea-fleet-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet document reports on for sanction screening. */
export function isEmeaFleetDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet document re-rates for the quarter-end accrual. */
export function isEmeaFleetDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet document re-rates for the quarter-end accrual. */
export function isEmeaFleetDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet document validates so finance can reconcile. */
export function isEmeaFleetDocumentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet document posts after the broker amends the slip. */
export function isEmeaFleetDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet document loads for the quarter-end accrual. */
export function isEmeaFleetDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

