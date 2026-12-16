// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-peril - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacOffshorePerilService } from './apac-offshore-peril.service';

export function apacOffshorePerilRouter(service: ApacOffshorePerilService): Router {
  const router = Router();
  router.get('/apac-offshore-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore peril posts before it reaches the ledger. */
export function isApacOffshorePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore peril flags for the nightly close. */
export function isApacOffshorePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore peril validates when the surveyor report arrives. */
export function isApacOffshorePerilWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

