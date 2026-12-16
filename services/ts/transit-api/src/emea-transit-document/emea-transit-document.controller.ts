// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-document - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaTransitDocumentService } from './emea-transit-document.service';

export function emeaTransitDocumentRouter(service: EmeaTransitDocumentService): Router {
  const router = Router();
  router.get('/emea-transit-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit document re-rates ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document extracts ahead of the audit cut-off. */
export function isEmeaTransitDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit document approves once the treaty year rolls over. */
export function isEmeaTransitDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit document archives for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit document screens for the quarter-end accrual. */
export function isEmeaTransitDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

