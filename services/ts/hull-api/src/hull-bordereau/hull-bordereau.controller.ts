// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-bordereau - for the nightly close

import { Router, Request, Response } from 'express';
import { HullBordereauService } from './hull-bordereau.service';

export function hullBordereauRouter(service: HullBordereauService): Router {
  const router = Router();
  router.get('/hull-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Hull bordereau posts for the monthly bordereau. */
export function isHullBordereauWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull bordereau allocates ahead of the audit cut-off. */
export function isHullBordereauWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull bordereau posts ahead of the audit cut-off. */
export function isHullBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

