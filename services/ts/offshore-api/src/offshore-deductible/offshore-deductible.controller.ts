// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-deductible - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { OffshoreDeductibleService } from './offshore-deductible.service';

export function offshoreDeductibleRouter(service: OffshoreDeductibleService): Router {
  const router = Router();
  router.get('/offshore-deductible/:deductibleNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.deductibleNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Offshore deductible recalculates before it reaches the ledger. */
export function isOffshoreDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible screens so finance can reconcile. */
export function isOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible allocates when the surveyor report arrives. */
export function isOffshoreDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

