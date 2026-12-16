// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-coverage - once the treaty year rolls over

import { Router, Request, Response } from 'express';
import { EmeaLiabilityCoverageService } from './emea-liability-coverage.service';

export function emeaLiabilityCoverageRouter(service: EmeaLiabilityCoverageService): Router {
  const router = Router();
  router.get('/emea-liability-coverage/:coverageNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.coverageNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability coverage re-rates for sanction screening. */
export function isEmeaLiabilityCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage reports on before it reaches the ledger. */
export function isEmeaLiabilityCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability coverage extracts for sanction screening. */
export function isEmeaLiabilityCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability coverage enriches for the quarter-end accrual. */
export function isEmeaLiabilityCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

