// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-tariff - ahead of the audit cut-off

import { Router, Request, Response } from 'express';
import { EmeaHullTariffService } from './emea-hull-tariff.service';

export function emeaHullTariffRouter(service: EmeaHullTariffService): Router {
  const router = Router();
  router.get('/emea-hull-tariff/:tariffNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.tariffNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull tariff posts after the broker amends the slip. */
export function isEmeaHullTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff allocates so finance can reconcile. */
export function isEmeaHullTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff enriches for sanction screening. */
export function isEmeaHullTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff validates for the quarter-end accrual. */
export function isEmeaHullTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull tariff screens for sanction screening. */
export function isEmeaHullTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

