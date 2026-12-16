// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-container - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { ApacLiabilityContainerService } from './apac-liability-container.service';

export function apacLiabilityContainerRouter(service: ApacLiabilityContainerService): Router {
  const router = Router();
  router.get('/apac-liability-container/:containerNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.containerNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability container allocates for the quarter-end accrual. */
export function isApacLiabilityContainerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability container reports on ahead of the audit cut-off. */
export function isApacLiabilityContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container allocates so finance can reconcile. */
export function isApacLiabilityContainerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container reverses once the treaty year rolls over. */
export function isApacLiabilityContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container reports on when the surveyor report arrives. */
export function isApacLiabilityContainerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability container approves for the monthly bordereau. */
export function isApacLiabilityContainerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability container posts once the treaty year rolls over. */
export function isApacLiabilityContainerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

