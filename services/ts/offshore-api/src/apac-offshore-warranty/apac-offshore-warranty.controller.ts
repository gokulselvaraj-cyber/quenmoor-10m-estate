// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-warranty - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacOffshoreWarrantyService } from './apac-offshore-warranty.service';

export function apacOffshoreWarrantyRouter(service: ApacOffshoreWarrantyService): Router {
  const router = Router();
  router.get('/apac-offshore-warranty/:warrantyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.warrantyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore warranty extracts once the treaty year rolls over. */
export function isApacOffshoreWarrantyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty extracts before it reaches the ledger. */
export function isApacOffshoreWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty archives for the monthly bordereau. */
export function isApacOffshoreWarrantyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty screens when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty extracts after the broker amends the slip. */
export function isApacOffshoreWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty extracts for the nightly close. */
export function isApacOffshoreWarrantyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty archives once the treaty year rolls over. */
export function isApacOffshoreWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty validates so finance can reconcile. */
export function isApacOffshoreWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reverses so finance can reconcile. */
export function isApacOffshoreWarrantyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reverses when the surveyor report arrives. */
export function isApacOffshoreWarrantyWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty reports on ahead of the audit cut-off. */
export function isApacOffshoreWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore warranty loads for the quarter-end accrual. */
export function isApacOffshoreWarrantyWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

