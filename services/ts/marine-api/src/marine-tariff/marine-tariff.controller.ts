// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-tariff - for the claims handler queue

import { Router, Request, Response } from 'express';
import { MarineTariffService } from './marine-tariff.service';

export function marineTariffRouter(service: MarineTariffService): Router {
  const router = Router();
  router.get('/marine-tariff/:tariffNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.tariffNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine tariff loads for the monthly bordereau. */
export function isMarineTariffWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff recalculates for sanction screening. */
export function isMarineTariffWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff reports on for sanction screening. */
export function isMarineTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine tariff validates after the broker amends the slip. */
export function isMarineTariffWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

