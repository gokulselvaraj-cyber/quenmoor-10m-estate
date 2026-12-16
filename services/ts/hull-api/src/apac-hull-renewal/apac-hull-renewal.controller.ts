// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-renewal - for the nightly close

import { Router, Request, Response } from 'express';
import { ApacHullRenewalService } from './apac-hull-renewal.service';

export function apacHullRenewalRouter(service: ApacHullRenewalService): Router {
  const router = Router();
  router.get('/apac-hull-renewal/:renewalNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.renewalNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac hull renewal validates when the surveyor report arrives. */
export function isApacHullRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal allocates for sanction screening. */
export function isApacHullRenewalWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull renewal reverses once the treaty year rolls over. */
export function isApacHullRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull renewal posts for the nightly close. */
export function isApacHullRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

