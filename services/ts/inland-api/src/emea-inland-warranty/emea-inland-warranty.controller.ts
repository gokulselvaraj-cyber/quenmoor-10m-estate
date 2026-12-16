// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-warranty - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaInlandWarrantyService } from './emea-inland-warranty.service';

export function emeaInlandWarrantyRouter(service: EmeaInlandWarrantyService): Router {
  const router = Router();
  router.get('/emea-inland-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland warranty screens for the quarter-end accrual. */
export function isEmeaInlandWarrantyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags for the claims handler queue. */
export function isEmeaInlandWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty screens for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags so finance can reconcile. */
export function isEmeaInlandWarrantyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty extracts for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty validates when the vessel changes flag. */
export function isEmeaInlandWarrantyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty posts before it reaches the ledger. */
export function isEmeaInlandWarrantyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reports on before it reaches the ledger. */
export function isEmeaInlandWarrantyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty flags so finance can reconcile. */
export function isEmeaInlandWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty reconciles for the claims handler queue. */
export function isEmeaInlandWarrantyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland warranty screens for the nightly close. */
export function isEmeaInlandWarrantyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty recalculates ahead of the audit cut-off. */
export function isEmeaInlandWarrantyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland warranty allocates for the monthly bordereau. */
export function isEmeaInlandWarrantyWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

