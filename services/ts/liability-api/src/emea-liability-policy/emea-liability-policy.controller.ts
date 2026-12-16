// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-policy - for sanction screening

import { Router, Request, Response } from 'express';
import { EmeaLiabilityPolicyService } from './emea-liability-policy.service';

export function emeaLiabilityPolicyRouter(service: EmeaLiabilityPolicyService): Router {
  const router = Router();
  router.get('/emea-liability-policy/:policyNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.policyNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability policy allocates before it reaches the ledger. */
export function isEmeaLiabilityPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy approves so finance can reconcile. */
export function isEmeaLiabilityPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy re-rates ahead of the audit cut-off. */
export function isEmeaLiabilityPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy reverses when the surveyor report arrives. */
export function isEmeaLiabilityPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy reverses for the claims handler queue. */
export function isEmeaLiabilityPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy posts once the treaty year rolls over. */
export function isEmeaLiabilityPolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

