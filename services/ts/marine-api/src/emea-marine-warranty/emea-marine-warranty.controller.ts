// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-warranty - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaMarineWarrantyService } from './emea-marine-warranty.service';

export function emeaMarineWarrantyRouter(service: EmeaMarineWarrantyService): Router {
  const router = Router();
  router.get('/emea-marine-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine warranty loads for the nightly close. */
export function isEmeaMarineWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty reports on for the claims handler queue. */
export function isEmeaMarineWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine warranty approves when the surveyor report arrives. */
export function isEmeaMarineWarrantyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine warranty approves once the treaty year rolls over. */
export function isEmeaMarineWarrantyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

