// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-manifest - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacReinsuranceManifestService } from './apac-reinsurance-manifest.service';

export function apacReinsuranceManifestRouter(service: ApacReinsuranceManifestService): Router {
  const router = Router();
  router.get('/apac-reinsurance-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance manifest validates for the monthly bordereau. */
export function isApacReinsuranceManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest screens for the quarter-end accrual. */
export function isApacReinsuranceManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest extracts when the surveyor report arrives. */
export function isApacReinsuranceManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance manifest extracts for the claims handler queue. */
export function isApacReinsuranceManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

