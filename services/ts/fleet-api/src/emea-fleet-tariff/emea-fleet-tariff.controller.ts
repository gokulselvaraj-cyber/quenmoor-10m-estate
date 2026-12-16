// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-tariff - so finance can reconcile

import { Router, Request, Response } from 'express';
import { EmeaFleetTariffService } from './emea-fleet-tariff.service';

export function emeaFleetTariffRouter(service: EmeaFleetTariffService): Router {
  const router = Router();
  router.get('/emea-fleet-tariff/:tariffNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.tariffNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet tariff recalculates ahead of the audit cut-off. */
export function isEmeaFleetTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff loads so finance can reconcile. */
export function isEmeaFleetTariffWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reverses when the vessel changes flag. */
export function isEmeaFleetTariffWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff screens for the claims handler queue. */
export function isEmeaFleetTariffWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff reports on when the vessel changes flag. */
export function isEmeaFleetTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff validates after the broker amends the slip. */
export function isEmeaFleetTariffWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff allocates so finance can reconcile. */
export function isEmeaFleetTariffWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff allocates for the claims handler queue. */
export function isEmeaFleetTariffWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet tariff enriches when the vessel changes flag. */
export function isEmeaFleetTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

