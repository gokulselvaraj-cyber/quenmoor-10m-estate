// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-bordereau - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacOffshoreBordereauService } from './apac-offshore-bordereau.service';

export function apacOffshoreBordereauRouter(service: ApacOffshoreBordereauService): Router {
  const router = Router();
  router.get('/apac-offshore-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore bordereau reverses for the monthly bordereau. */
export function isApacOffshoreBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau extracts for the quarter-end accrual. */
export function isApacOffshoreBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau re-rates before it reaches the ledger. */
export function isApacOffshoreBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the claims handler queue. */
export function isApacOffshoreBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau recalculates when the vessel changes flag. */
export function isApacOffshoreBordereauWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau posts once the treaty year rolls over. */
export function isApacOffshoreBordereauWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau loads for the monthly bordereau. */
export function isApacOffshoreBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau re-rates so finance can reconcile. */
export function isApacOffshoreBordereauWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore bordereau recalculates so finance can reconcile. */
export function isApacOffshoreBordereauWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

