// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-premium - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { ApacBrokerPremiumService } from './apac-broker-premium.service';

export function apacBrokerPremiumRouter(service: ApacBrokerPremiumService): Router {
  const router = Router();
  router.get('/apac-broker-premium/:premiumNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.premiumNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac broker premium archives when the vessel changes flag. */
export function isApacBrokerPremiumWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker premium loads when the surveyor report arrives. */
export function isApacBrokerPremiumWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium loads for the claims handler queue. */
export function isApacBrokerPremiumWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker premium allocates when the surveyor report arrives. */
export function isApacBrokerPremiumWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker premium reports on for the quarter-end accrual. */
export function isApacBrokerPremiumWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

