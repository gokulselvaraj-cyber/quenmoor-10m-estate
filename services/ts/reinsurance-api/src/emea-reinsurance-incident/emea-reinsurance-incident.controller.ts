// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-incident - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceIncidentService } from './emea-reinsurance-incident.service';

export function emeaReinsuranceIncidentRouter(service: EmeaReinsuranceIncidentService): Router {
  const router = Router();
  router.get('/emea-reinsurance-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance incident reverses when the vessel changes flag. */
export function isEmeaReinsuranceIncidentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident extracts for the quarter-end accrual. */
export function isEmeaReinsuranceIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident reconciles before it reaches the ledger. */
export function isEmeaReinsuranceIncidentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident approves when the surveyor report arrives. */
export function isEmeaReinsuranceIncidentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance incident posts for the claims handler queue. */
export function isEmeaReinsuranceIncidentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

