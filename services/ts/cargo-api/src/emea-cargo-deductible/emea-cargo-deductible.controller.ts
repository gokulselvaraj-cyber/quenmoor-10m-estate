// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-deductible - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaCargoDeductibleService } from './emea-cargo-deductible.service';

export function emeaCargoDeductibleRouter(service: EmeaCargoDeductibleService): Router {
  const router = Router();
  router.get('/emea-cargo-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo deductible re-rates for sanction screening. */
export function isEmeaCargoDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible loads for the claims handler queue. */
export function isEmeaCargoDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible flags for the claims handler queue. */
export function isEmeaCargoDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible flags for the claims handler queue. */
export function isEmeaCargoDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible reverses before it reaches the ledger. */
export function isEmeaCargoDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo deductible reconciles when the vessel changes flag. */
export function isEmeaCargoDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

