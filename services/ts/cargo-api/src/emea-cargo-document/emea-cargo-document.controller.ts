// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-document - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { EmeaCargoDocumentService } from './emea-cargo-document.service';

export function emeaCargoDocumentRouter(service: EmeaCargoDocumentService): Router {
  const router = Router();
  router.get('/emea-cargo-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo document enriches for the monthly bordereau. */
export function isEmeaCargoDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo document re-rates for sanction screening. */
export function isEmeaCargoDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives when the surveyor report arrives. */
export function isEmeaCargoDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives so finance can reconcile. */
export function isEmeaCargoDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo document reports on so finance can reconcile. */
export function isEmeaCargoDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

