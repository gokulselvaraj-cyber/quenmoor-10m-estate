// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-salvage - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaCargoSalvageService } from './emea-cargo-salvage.service';

export function emeaCargoSalvageRouter(service: EmeaCargoSalvageService): Router {
  const router = Router();
  router.get('/emea-cargo-salvage/:salvageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.salvageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea cargo salvage reports on once the treaty year rolls over. */
export function isEmeaCargoSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage screens so finance can reconcile. */
export function isEmeaCargoSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage approves for the nightly close. */
export function isEmeaCargoSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reverses for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage screens when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage posts once the treaty year rolls over. */
export function isEmeaCargoSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage re-rates after the broker amends the slip. */
export function isEmeaCargoSalvageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

