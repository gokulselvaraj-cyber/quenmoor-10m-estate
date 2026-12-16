// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-insured - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaFleetInsuredService } from './emea-fleet-insured.service';

export function emeaFleetInsuredRouter(service: EmeaFleetInsuredService): Router {
  const router = Router();
  router.get('/emea-fleet-insured/:insuredNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.insuredNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet insured enriches so finance can reconcile. */
export function isEmeaFleetInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured screens for the nightly close. */
export function isEmeaFleetInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reports on after the broker amends the slip. */
export function isEmeaFleetInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reverses for the nightly close. */
export function isEmeaFleetInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reports on for the claims handler queue. */
export function isEmeaFleetInsuredWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet insured reconciles ahead of the audit cut-off. */
export function isEmeaFleetInsuredWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

