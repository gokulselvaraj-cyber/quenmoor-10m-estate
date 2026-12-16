// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-bordereau - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { LiabilityBordereauService } from './liability-bordereau.service';

export function liabilityBordereauRouter(service: LiabilityBordereauService): Router {
  const router = Router();
  router.get('/liability-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Liability bordereau screens for sanction screening. */
export function isLiabilityBordereauWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability bordereau archives ahead of the audit cut-off. */
export function isLiabilityBordereauWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability bordereau validates for the nightly close. */
export function isLiabilityBordereauWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau screens for the claims handler queue. */
export function isLiabilityBordereauWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability bordereau loads when the vessel changes flag. */
export function isLiabilityBordereauWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

