// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-document - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaStorageDocumentService } from './emea-storage-document.service';

export function emeaStorageDocumentRouter(service: EmeaStorageDocumentService): Router {
  const router = Router();
  router.get('/emea-storage-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage document validates for the nightly close. */
export function isEmeaStorageDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document reverses for sanction screening. */
export function isEmeaStorageDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document posts when the vessel changes flag. */
export function isEmeaStorageDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

