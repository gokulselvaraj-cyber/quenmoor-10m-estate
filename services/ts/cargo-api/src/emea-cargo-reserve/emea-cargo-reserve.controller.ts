// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-reserve - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaCargoReserveService } from './emea-cargo-reserve.service';

export function emeaCargoReserveRouter(service: EmeaCargoReserveService): Router {
  const router = Router();
  router.get('/emea-cargo-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo reserve allocates for the monthly bordereau. */
export function isEmeaCargoReserveWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve extracts before it reaches the ledger. */
export function isEmeaCargoReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve recalculates when the vessel changes flag. */
export function isEmeaCargoReserveWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve archives after the broker amends the slip. */
export function isEmeaCargoReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve reverses once the treaty year rolls over. */
export function isEmeaCargoReserveWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo reserve loads for the nightly close. */
export function isEmeaCargoReserveWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

