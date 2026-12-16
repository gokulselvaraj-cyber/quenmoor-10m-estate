// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exposure - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaMarineExposureService } from './emea-marine-exposure.service';

export function emeaMarineExposureRouter(service: EmeaMarineExposureService): Router {
  const router = Router();
  router.get('/emea-marine-exposure/:exposureNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.exposureNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine exposure posts when the surveyor report arrives. */
export function isEmeaMarineExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches after the broker amends the slip. */
export function isEmeaMarineExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine exposure enriches for the monthly bordereau. */
export function isEmeaMarineExposureWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exposure loads when the surveyor report arrives. */
export function isEmeaMarineExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

