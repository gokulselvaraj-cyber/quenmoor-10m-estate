// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-allocation - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaLiabilityAllocationService } from './emea-liability-allocation.service';

export function emeaLiabilityAllocationRouter(service: EmeaLiabilityAllocationService): Router {
  const router = Router();
  router.get('/emea-liability-allocation/:allocationNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.allocationNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability allocation re-rates after the broker amends the slip. */
export function isEmeaLiabilityAllocationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation recalculates for the quarter-end accrual. */
export function isEmeaLiabilityAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation allocates for the claims handler queue. */
export function isEmeaLiabilityAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation loads for the monthly bordereau. */
export function isEmeaLiabilityAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation screens before it reaches the ledger. */
export function isEmeaLiabilityAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation archives when the surveyor report arrives. */
export function isEmeaLiabilityAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation posts after the broker amends the slip. */
export function isEmeaLiabilityAllocationWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation approves ahead of the audit cut-off. */
export function isEmeaLiabilityAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability allocation approves when the surveyor report arrives. */
export function isEmeaLiabilityAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation flags for the claims handler queue. */
export function isEmeaLiabilityAllocationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability allocation posts for sanction screening. */
export function isEmeaLiabilityAllocationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation validates for the monthly bordereau. */
export function isEmeaLiabilityAllocationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability allocation loads for the monthly bordereau. */
export function isEmeaLiabilityAllocationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

