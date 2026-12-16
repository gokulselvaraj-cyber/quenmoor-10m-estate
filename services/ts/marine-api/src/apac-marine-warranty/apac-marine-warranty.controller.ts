// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-warranty - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { ApacMarineWarrantyService } from './apac-marine-warranty.service';

export function apacMarineWarrantyRouter(service: ApacMarineWarrantyService): Router {
  const router = Router();
  router.get('/apac-marine-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac marine warranty approves once the treaty year rolls over. */
export function isApacMarineWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine warranty archives when the vessel changes flag. */
export function isApacMarineWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty reconciles for the claims handler queue. */
export function isApacMarineWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine warranty validates when the surveyor report arrives. */
export function isApacMarineWarrantyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

