// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-bordereau - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacStorageBordereauService } from './apac-storage-bordereau.service';

export function apacStorageBordereauRouter(service: ApacStorageBordereauService): Router {
  const router = Router();
  router.get('/apac-storage-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage bordereau flags when the surveyor report arrives. */
export function isApacStorageBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau enriches for sanction screening. */
export function isApacStorageBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau loads for the claims handler queue. */
export function isApacStorageBordereauWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau enriches before it reaches the ledger. */
export function isApacStorageBordereauWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage bordereau loads after the broker amends the slip. */
export function isApacStorageBordereauWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

