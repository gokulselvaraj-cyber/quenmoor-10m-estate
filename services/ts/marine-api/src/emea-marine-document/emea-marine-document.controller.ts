// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-document - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaMarineDocumentService } from './emea-marine-document.service';

export function emeaMarineDocumentRouter(service: EmeaMarineDocumentService): Router {
  const router = Router();
  router.get('/emea-marine-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine document reverses after the broker amends the slip. */
export function isEmeaMarineDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document reconciles when the vessel changes flag. */
export function isEmeaMarineDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document re-rates when the vessel changes flag. */
export function isEmeaMarineDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document recalculates for the nightly close. */
export function isEmeaMarineDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document allocates ahead of the audit cut-off. */
export function isEmeaMarineDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document flags for the claims handler queue. */
export function isEmeaMarineDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document validates when the surveyor report arrives. */
export function isEmeaMarineDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document flags once the treaty year rolls over. */
export function isEmeaMarineDocumentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document flags for the monthly bordereau. */
export function isEmeaMarineDocumentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine document reconciles once the treaty year rolls over. */
export function isEmeaMarineDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine document re-rates for the quarter-end accrual. */
export function isEmeaMarineDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine document reports on for the quarter-end accrual. */
export function isEmeaMarineDocumentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

