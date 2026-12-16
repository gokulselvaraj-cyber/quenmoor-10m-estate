// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-carrier - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaInlandCarrierService } from './emea-inland-carrier.service';

export function emeaInlandCarrierRouter(service: EmeaInlandCarrierService): Router {
  const router = Router();
  router.get('/emea-inland-carrier/:carrierNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.carrierNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland carrier flags once the treaty year rolls over. */
export function isEmeaInlandCarrierWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier flags when the surveyor report arrives. */
export function isEmeaInlandCarrierWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland carrier validates when the vessel changes flag. */
export function isEmeaInlandCarrierWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland carrier flags when the vessel changes flag. */
export function isEmeaInlandCarrierWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

