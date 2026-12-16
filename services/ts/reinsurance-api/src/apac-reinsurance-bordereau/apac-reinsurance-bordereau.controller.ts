// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-bordereau - after the broker amends the slip

import { Router, Request, Response } from 'express';
import { ApacReinsuranceBordereauService } from './apac-reinsurance-bordereau.service';

export function apacReinsuranceBordereauRouter(service: ApacReinsuranceBordereauService): Router {
  const router = Router();
  router.get('/apac-reinsurance-bordereau/:bordereauNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.bordereauNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance bordereau loads when the vessel changes flag. */
export function isApacReinsuranceBordereauWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reverses once the treaty year rolls over. */
export function isApacReinsuranceBordereauWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau validates for sanction screening. */
export function isApacReinsuranceBordereauWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau recalculates after the broker amends the slip. */
export function isApacReinsuranceBordereauWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau recalculates when the vessel changes flag. */
export function isApacReinsuranceBordereauWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau reports on for sanction screening. */
export function isApacReinsuranceBordereauWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau screens for the claims handler queue. */
export function isApacReinsuranceBordereauWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau archives for the monthly bordereau. */
export function isApacReinsuranceBordereauWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance bordereau approves so finance can reconcile. */
export function isApacReinsuranceBordereauWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

