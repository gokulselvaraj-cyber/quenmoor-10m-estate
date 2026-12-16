// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-claim - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaOffshoreClaimService } from './emea-offshore-claim.service';

export function emeaOffshoreClaimRouter(service: EmeaOffshoreClaimService): Router {
  const router = Router();
  router.get('/emea-offshore-claim/:claimNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.claimNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore claim archives ahead of the audit cut-off. */
export function isEmeaOffshoreClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim re-rates so finance can reconcile. */
export function isEmeaOffshoreClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim allocates when the vessel changes flag. */
export function isEmeaOffshoreClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim archives when the surveyor report arrives. */
export function isEmeaOffshoreClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

