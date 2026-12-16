// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-port - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacOffshorePortService } from './apac-offshore-port.service';

export function apacOffshorePortRouter(service: ApacOffshorePortService): Router {
  const router = Router();
  router.get('/apac-offshore-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore port archives for sanction screening. */
export function isApacOffshorePortWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore port re-rates when the surveyor report arrives. */
export function isApacOffshorePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore port flags for sanction screening. */
export function isApacOffshorePortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

