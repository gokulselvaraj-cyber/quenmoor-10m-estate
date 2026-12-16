// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-document - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacCargoDocumentService } from './apac-cargo-document.service';

export function apacCargoDocumentRouter(service: ApacCargoDocumentService): Router {
  const router = Router();
  router.get('/apac-cargo-document/:documentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.documentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo document extracts for the quarter-end accrual. */
export function isApacCargoDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document validates for the quarter-end accrual. */
export function isApacCargoDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document extracts once the treaty year rolls over. */
export function isApacCargoDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document posts so finance can reconcile. */
export function isApacCargoDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document enriches for the nightly close. */
export function isApacCargoDocumentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document posts for the quarter-end accrual. */
export function isApacCargoDocumentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo document reconciles once the treaty year rolls over. */
export function isApacCargoDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo document allocates when the surveyor report arrives. */
export function isApacCargoDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

