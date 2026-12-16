// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-warranty - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacCargoWarrantyService } from './apac-cargo-warranty.service';

export function apacCargoWarrantyRouter(service: ApacCargoWarrantyService): Router {
  const router = Router();
  router.get('/apac-cargo-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo warranty recalculates for the quarter-end accrual. */
export function isApacCargoWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty re-rates once the treaty year rolls over. */
export function isApacCargoWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty allocates for the claims handler queue. */
export function isApacCargoWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo warranty reports on for sanction screening. */
export function isApacCargoWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

