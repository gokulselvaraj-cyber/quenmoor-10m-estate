// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-endorsement - so finance can reconcile

import { Router, Request, Response } from 'express';
import { ApacCargoEndorsementService } from './apac-cargo-endorsement.service';

export function apacCargoEndorsementRouter(service: ApacCargoEndorsementService): Router {
  const router = Router();
  router.get('/apac-cargo-endorsement/:endorsementNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.endorsementNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac cargo endorsement reports on when the vessel changes flag. */
export function isApacCargoEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement allocates once the treaty year rolls over. */
export function isApacCargoEndorsementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement flags ahead of the audit cut-off. */
export function isApacCargoEndorsementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reports on ahead of the audit cut-off. */
export function isApacCargoEndorsementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reconciles once the treaty year rolls over. */
export function isApacCargoEndorsementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo endorsement reverses so finance can reconcile. */
export function isApacCargoEndorsementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

