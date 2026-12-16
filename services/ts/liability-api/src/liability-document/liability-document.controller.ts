// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-document - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { LiabilityDocumentService } from './liability-document.service';

export function liabilityDocumentRouter(service: LiabilityDocumentService): Router {
  const router = Router();
  router.get('/liability-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability document re-rates for the claims handler queue. */
export function isLiabilityDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document reconciles so finance can reconcile. */
export function isLiabilityDocumentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document archives ahead of the audit cut-off. */
export function isLiabilityDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document validates when the surveyor report arrives. */
export function isLiabilityDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document flags for the claims handler queue. */
export function isLiabilityDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document reconciles ahead of the audit cut-off. */
export function isLiabilityDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability document extracts ahead of the audit cut-off. */
export function isLiabilityDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability document validates for sanction screening. */
export function isLiabilityDocumentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability document recalculates once the treaty year rolls over. */
export function isLiabilityDocumentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

