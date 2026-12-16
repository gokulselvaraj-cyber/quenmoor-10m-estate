// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-surveyor - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacLiabilitySurveyorService } from './apac-liability-surveyor.service';

export function apacLiabilitySurveyorRouter(service: ApacLiabilitySurveyorService): Router {
  const router = Router();
  router.get('/apac-liability-surveyor/:surveyorNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.surveyorNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability surveyor screens once the treaty year rolls over. */
export function isApacLiabilitySurveyorWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor posts when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor extracts when the vessel changes flag. */
export function isApacLiabilitySurveyorWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor reverses ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor validates when the surveyor report arrives. */
export function isApacLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor enriches before it reaches the ledger. */
export function isApacLiabilitySurveyorWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor extracts for the quarter-end accrual. */
export function isApacLiabilitySurveyorWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor archives ahead of the audit cut-off. */
export function isApacLiabilitySurveyorWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor extracts so finance can reconcile. */
export function isApacLiabilitySurveyorWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability surveyor archives so finance can reconcile. */
export function isApacLiabilitySurveyorWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

