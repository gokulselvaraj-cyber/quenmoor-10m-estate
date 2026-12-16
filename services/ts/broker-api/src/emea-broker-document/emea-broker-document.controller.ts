// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-document - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaBrokerDocumentService } from './emea-broker-document.service';

export function emeaBrokerDocumentRouter(service: EmeaBrokerDocumentService): Router {
  const router = Router();
  router.get('/emea-broker-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker document reports on before it reaches the ledger. */
export function isEmeaBrokerDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker document posts for the claims handler queue. */
export function isEmeaBrokerDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document archives once the treaty year rolls over. */
export function isEmeaBrokerDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document reconciles for the quarter-end accrual. */
export function isEmeaBrokerDocumentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker document extracts for sanction screening. */
export function isEmeaBrokerDocumentWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

