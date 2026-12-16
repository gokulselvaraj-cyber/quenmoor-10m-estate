// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-peril - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacLiabilityPerilService } from './apac-liability-peril.service';

export function apacLiabilityPerilRouter(service: ApacLiabilityPerilService): Router {
  const router = Router();
  router.get('/apac-liability-peril/:perilNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.perilNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability peril posts after the broker amends the slip. */
export function isApacLiabilityPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril allocates ahead of the audit cut-off. */
export function isApacLiabilityPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril extracts when the vessel changes flag. */
export function isApacLiabilityPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril flags for the nightly close. */
export function isApacLiabilityPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril recalculates when the surveyor report arrives. */
export function isApacLiabilityPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril approves after the broker amends the slip. */
export function isApacLiabilityPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril screens once the treaty year rolls over. */
export function isApacLiabilityPerilWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril approves for the monthly bordereau. */
export function isApacLiabilityPerilWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches once the treaty year rolls over. */
export function isApacLiabilityPerilWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril re-rates once the treaty year rolls over. */
export function isApacLiabilityPerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril re-rates for the claims handler queue. */
export function isApacLiabilityPerilWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

