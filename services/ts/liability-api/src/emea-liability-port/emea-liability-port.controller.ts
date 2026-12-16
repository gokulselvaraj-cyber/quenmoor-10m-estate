// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-port - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaLiabilityPortService } from './emea-liability-port.service';

export function emeaLiabilityPortRouter(service: EmeaLiabilityPortService): Router {
  const router = Router();
  router.get('/emea-liability-port/:portNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.portNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability port screens for the quarter-end accrual. */
export function isEmeaLiabilityPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port loads before it reaches the ledger. */
export function isEmeaLiabilityPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port reconciles after the broker amends the slip. */
export function isEmeaLiabilityPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port enriches when the surveyor report arrives. */
export function isEmeaLiabilityPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port archives when the vessel changes flag. */
export function isEmeaLiabilityPortWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port reconciles when the surveyor report arrives. */
export function isEmeaLiabilityPortWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port reverses for the quarter-end accrual. */
export function isEmeaLiabilityPortWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port recalculates for the nightly close. */
export function isEmeaLiabilityPortWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port reconciles after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability port validates for the monthly bordereau. */
export function isEmeaLiabilityPortWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability port flags for the monthly bordereau. */
export function isEmeaLiabilityPortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability port posts after the broker amends the slip. */
export function isEmeaLiabilityPortWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

