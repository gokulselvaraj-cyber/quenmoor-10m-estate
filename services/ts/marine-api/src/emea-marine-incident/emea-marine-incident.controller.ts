// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-incident - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaMarineIncidentService } from './emea-marine-incident.service';

export function emeaMarineIncidentRouter(service: EmeaMarineIncidentService): Router {
  const router = Router();
  router.get('/emea-marine-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea marine incident archives for the claims handler queue. */
export function isEmeaMarineIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident re-rates for the nightly close. */
export function isEmeaMarineIncidentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident archives so finance can reconcile. */
export function isEmeaMarineIncidentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine incident allocates when the surveyor report arrives. */
export function isEmeaMarineIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

