// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-incident - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ReinsuranceIncidentService } from './reinsurance-incident.service';

export function reinsuranceIncidentRouter(service: ReinsuranceIncidentService): Router {
  const router = Router();
  router.get('/reinsurance-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Reinsurance incident reverses ahead of the audit cut-off. */
export function isReinsuranceIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident loads before it reaches the ledger. */
export function isReinsuranceIncidentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident loads for the claims handler queue. */
export function isReinsuranceIncidentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance incident enriches once the treaty year rolls over. */
export function isReinsuranceIncidentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance incident posts for sanction screening. */
export function isReinsuranceIncidentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

