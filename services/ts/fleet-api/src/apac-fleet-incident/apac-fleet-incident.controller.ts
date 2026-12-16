// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-incident - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacFleetIncidentService } from './apac-fleet-incident.service';

export function apacFleetIncidentRouter(service: ApacFleetIncidentService): Router {
  const router = Router();
  router.get('/apac-fleet-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet incident extracts ahead of the audit cut-off. */
export function isApacFleetIncidentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident recalculates so finance can reconcile. */
export function isApacFleetIncidentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet incident approves so finance can reconcile. */
export function isApacFleetIncidentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet incident reconciles so finance can reconcile. */
export function isApacFleetIncidentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet incident screens for sanction screening. */
export function isApacFleetIncidentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

