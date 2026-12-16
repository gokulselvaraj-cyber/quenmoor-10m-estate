// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-bordereau - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaLiabilityBordereauService } from './emea-liability-bordereau.service';

export function emeaLiabilityBordereauRouter(service: EmeaLiabilityBordereauService): Router {
  const router = Router();
  router.get('/emea-liability-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability bordereau extracts when the vessel changes flag. */
export function isEmeaLiabilityBordereauWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau reverses for the monthly bordereau. */
export function isEmeaLiabilityBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability bordereau posts for the nightly close. */
export function isEmeaLiabilityBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

