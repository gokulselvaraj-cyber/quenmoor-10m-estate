// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-document - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { MarineDocumentService } from './marine-document.service';

export function marineDocumentRouter(service: MarineDocumentService): Router {
  const router = Router();
  router.get('/marine-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine document archives before it reaches the ledger. */
export function isMarineDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document enriches for sanction screening. */
export function isMarineDocumentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document validates for the quarter-end accrual. */
export function isMarineDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine document allocates for the monthly bordereau. */
export function isMarineDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

