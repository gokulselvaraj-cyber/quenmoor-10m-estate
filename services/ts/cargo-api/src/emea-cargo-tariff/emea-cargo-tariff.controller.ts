// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-tariff - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaCargoTariffService } from './emea-cargo-tariff.service';

export function emeaCargoTariffRouter(service: EmeaCargoTariffService): Router {
  const router = Router();
  router.get('/emea-cargo-tariff/:tariffNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.tariffNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo tariff posts when the surveyor report arrives. */
export function isEmeaCargoTariffWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reconciles for sanction screening. */
export function isEmeaCargoTariffWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff approves for sanction screening. */
export function isEmeaCargoTariffWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo tariff reconciles when the surveyor report arrives. */
export function isEmeaCargoTariffWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

