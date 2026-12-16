// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-incident - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacHullIncidentService } from './apac-hull-incident.service';

export function apacHullIncidentRouter(service: ApacHullIncidentService): Router {
  const router = Router();
  router.get('/apac-hull-incident/:incidentNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.incidentNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull incident extracts when the vessel changes flag. */
export function isApacHullIncidentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident enriches for the nightly close. */
export function isApacHullIncidentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull incident allocates when the vessel changes flag. */
export function isApacHullIncidentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident posts for the quarter-end accrual. */
export function isApacHullIncidentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull incident extracts when the surveyor report arrives. */
export function isApacHullIncidentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

