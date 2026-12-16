// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-incident - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { EmeaTransitIncidentService } from './emea-transit-incident.service';

export function emeaTransitIncidentRouter(service: EmeaTransitIncidentService): Router {
  const router = Router();
  router.get('/emea-transit-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit incident reverses ahead of the audit cut-off. */
export function isEmeaTransitIncidentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit incident reconciles for the monthly bordereau. */
export function isEmeaTransitIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit incident loads so finance can reconcile. */
export function isEmeaTransitIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

