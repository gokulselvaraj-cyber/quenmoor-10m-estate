// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-quote - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaStorageQuoteService } from './emea-storage-quote.service';

export function emeaStorageQuoteRouter(service: EmeaStorageQuoteService): Router {
  const router = Router();
  router.get('/emea-storage-quote/:quoteNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.quoteNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage quote archives for sanction screening. */
export function isEmeaStorageQuoteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote extracts for the nightly close. */
export function isEmeaStorageQuoteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote allocates when the vessel changes flag. */
export function isEmeaStorageQuoteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote enriches when the surveyor report arrives. */
export function isEmeaStorageQuoteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote reconciles after the broker amends the slip. */
export function isEmeaStorageQuoteWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote enriches for the nightly close. */
export function isEmeaStorageQuoteWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage quote flags after the broker amends the slip. */
export function isEmeaStorageQuoteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote validates for the claims handler queue. */
export function isEmeaStorageQuoteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage quote reports on for the nightly close. */
export function isEmeaStorageQuoteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage quote reverses for the nightly close. */
export function isEmeaStorageQuoteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

