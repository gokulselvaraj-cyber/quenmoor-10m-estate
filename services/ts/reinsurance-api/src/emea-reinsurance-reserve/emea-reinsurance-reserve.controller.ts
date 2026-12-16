// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-reserve - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaReinsuranceReserveService } from './emea-reinsurance-reserve.service';

export function emeaReinsuranceReserveRouter(service: EmeaReinsuranceReserveService): Router {
  const router = Router();
  router.get('/emea-reinsurance-reserve/:reserveNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.reserveNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea reinsurance reserve allocates so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve screens once the treaty year rolls over. */
export function isEmeaReinsuranceReserveWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve screens when the surveyor report arrives. */
export function isEmeaReinsuranceReserveWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve loads so finance can reconcile. */
export function isEmeaReinsuranceReserveWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve flags for the nightly close. */
export function isEmeaReinsuranceReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve loads for the monthly bordereau. */
export function isEmeaReinsuranceReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance reserve posts for the quarter-end accrual. */
export function isEmeaReinsuranceReserveWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

