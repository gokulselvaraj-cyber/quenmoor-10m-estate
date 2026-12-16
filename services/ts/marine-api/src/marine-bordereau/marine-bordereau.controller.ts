// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-bordereau - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { MarineBordereauService } from './marine-bordereau.service';

export function marineBordereauRouter(service: MarineBordereauService): Router {
  const router = Router();
  router.get('/marine-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine bordereau re-rates for the claims handler queue. */
export function isMarineBordereauWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau reconciles so finance can reconcile. */
export function isMarineBordereauWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau screens for sanction screening. */
export function isMarineBordereauWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau enriches ahead of the audit cut-off. */
export function isMarineBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau flags ahead of the audit cut-off. */
export function isMarineBordereauWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau approves after the broker amends the slip. */
export function isMarineBordereauWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine bordereau approves before it reaches the ledger. */
export function isMarineBordereauWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau loads for the claims handler queue. */
export function isMarineBordereauWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine bordereau reverses for the nightly close. */
export function isMarineBordereauWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine bordereau posts so finance can reconcile. */
export function isMarineBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

