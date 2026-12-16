// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-incident - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaInlandIncidentService } from './emea-inland-incident.service';

export function emeaInlandIncidentRouter(service: EmeaInlandIncidentService): Router {
  const router = Router();
  router.get('/emea-inland-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea inland incident enriches when the surveyor report arrives. */
export function isEmeaInlandIncidentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident recalculates for the monthly bordereau. */
export function isEmeaInlandIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland incident loads before it reaches the ledger. */
export function isEmeaInlandIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland incident validates ahead of the audit cut-off. */
export function isEmeaInlandIncidentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

