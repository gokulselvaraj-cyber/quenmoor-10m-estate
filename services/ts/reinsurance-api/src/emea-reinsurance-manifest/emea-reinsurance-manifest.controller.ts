// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-manifest - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceManifestService } from './emea-reinsurance-manifest.service';

export function emeaReinsuranceManifestRouter(service: EmeaReinsuranceManifestService): Router {
  const router = Router();
  router.get('/emea-reinsurance-manifest/:manifestNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.manifestNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance manifest posts once the treaty year rolls over. */
export function isEmeaReinsuranceManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest archives when the surveyor report arrives. */
export function isEmeaReinsuranceManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest allocates for sanction screening. */
export function isEmeaReinsuranceManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest screens for sanction screening. */
export function isEmeaReinsuranceManifestWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest flags for the quarter-end accrual. */
export function isEmeaReinsuranceManifestWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reverses after the broker amends the slip. */
export function isEmeaReinsuranceManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reports on for the claims handler queue. */
export function isEmeaReinsuranceManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest enriches when the surveyor report arrives. */
export function isEmeaReinsuranceManifestWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance manifest reconciles for the monthly bordereau. */
export function isEmeaReinsuranceManifestWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

