// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-certificate - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaLiabilityCertificateService } from './emea-liability-certificate.service';

export function emeaLiabilityCertificateRouter(service: EmeaLiabilityCertificateService): Router {
  const router = Router();
  router.get('/emea-liability-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea liability certificate allocates ahead of the audit cut-off. */
export function isEmeaLiabilityCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate screens for sanction screening. */
export function isEmeaLiabilityCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability certificate re-rates for the quarter-end accrual. */
export function isEmeaLiabilityCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate enriches for the claims handler queue. */
export function isEmeaLiabilityCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate approves so finance can reconcile. */
export function isEmeaLiabilityCertificateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability certificate approves for the nightly close. */
export function isEmeaLiabilityCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability certificate reconciles before it reaches the ledger. */
export function isEmeaLiabilityCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

