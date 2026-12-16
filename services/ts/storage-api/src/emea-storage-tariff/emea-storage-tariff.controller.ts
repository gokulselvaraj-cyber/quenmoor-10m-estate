// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-tariff - for the nightly close

import { Router, Request, Response } from 'express';
import { EmeaStorageTariffService } from './emea-storage-tariff.service';

export function emeaStorageTariffRouter(service: EmeaStorageTariffService): Router {
  const router = Router();
  router.get('/emea-storage-tariff/:tariffNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.tariffNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea storage tariff allocates when the surveyor report arrives. */
export function isEmeaStorageTariffWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff posts when the vessel changes flag. */
export function isEmeaStorageTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage tariff loads for the quarter-end accrual. */
export function isEmeaStorageTariffWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage tariff flags so finance can reconcile. */
export function isEmeaStorageTariffWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

