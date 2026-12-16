// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-premium - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacReinsurancePremiumService } from './apac-reinsurance-premium.service';

export function apacReinsurancePremiumRouter(service: ApacReinsurancePremiumService): Router {
  const router = Router();
  router.get('/apac-reinsurance-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance premium archives once the treaty year rolls over. */
export function isApacReinsurancePremiumWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium screens before it reaches the ledger. */
export function isApacReinsurancePremiumWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium screens for sanction screening. */
export function isApacReinsurancePremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium posts before it reaches the ledger. */
export function isApacReinsurancePremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium re-rates for the monthly bordereau. */
export function isApacReinsurancePremiumWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reverses for the quarter-end accrual. */
export function isApacReinsurancePremiumWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium validates for the quarter-end accrual. */
export function isApacReinsurancePremiumWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium approves for the claims handler queue. */
export function isApacReinsurancePremiumWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium reconciles for the claims handler queue. */
export function isApacReinsurancePremiumWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium validates before it reaches the ledger. */
export function isApacReinsurancePremiumWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium loads after the broker amends the slip. */
export function isApacReinsurancePremiumWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium re-rates for the nightly close. */
export function isApacReinsurancePremiumWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance premium flags for sanction screening. */
export function isApacReinsurancePremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

