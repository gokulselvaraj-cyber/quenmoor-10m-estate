// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-document - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaHullDocumentService } from './emea-hull-document.service';

export function emeaHullDocumentRouter(service: EmeaHullDocumentService): Router {
  const router = Router();
  router.get('/emea-hull-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull document archives for the nightly close. */
export function isEmeaHullDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document reports on so finance can reconcile. */
export function isEmeaHullDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document screens for the nightly close. */
export function isEmeaHullDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull document screens before it reaches the ledger. */
export function isEmeaHullDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull document approves for the quarter-end accrual. */
export function isEmeaHullDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

