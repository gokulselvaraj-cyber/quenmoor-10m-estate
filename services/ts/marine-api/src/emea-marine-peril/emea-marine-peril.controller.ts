// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-peril - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaMarinePerilService } from './emea-marine-peril.service';

export function emeaMarinePerilRouter(service: EmeaMarinePerilService): Router {
  const router = Router();
  router.get('/emea-marine-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine peril extracts once the treaty year rolls over. */
export function isEmeaMarinePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril posts when the surveyor report arrives. */
export function isEmeaMarinePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril reconciles when the surveyor report arrives. */
export function isEmeaMarinePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine peril recalculates for the monthly bordereau. */
export function isEmeaMarinePerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine peril approves for sanction screening. */
export function isEmeaMarinePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

