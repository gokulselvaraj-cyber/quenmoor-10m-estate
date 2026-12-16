// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-slip - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacLiabilitySlipService } from './apac-liability-slip.service';

export function apacLiabilitySlipRouter(service: ApacLiabilitySlipService): Router {
  const router = Router();
  router.get('/apac-liability-slip/:slipNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.slipNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability slip re-rates when the surveyor report arrives. */
export function isApacLiabilitySlipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip flags once the treaty year rolls over. */
export function isApacLiabilitySlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability slip reverses for the claims handler queue. */
export function isApacLiabilitySlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability slip reverses for sanction screening. */
export function isApacLiabilitySlipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability slip reverses for sanction screening. */
export function isApacLiabilitySlipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

