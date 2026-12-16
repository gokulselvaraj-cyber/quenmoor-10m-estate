// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-certificate - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacProjectCertificateService } from './apac-project-certificate.service';

export function apacProjectCertificateRouter(service: ApacProjectCertificateService): Router {
  const router = Router();
  router.get('/apac-project-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac project certificate extracts for the nightly close. */
export function isApacProjectCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate loads for sanction screening. */
export function isApacProjectCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project certificate loads for the claims handler queue. */
export function isApacProjectCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project certificate reconciles so finance can reconcile. */
export function isApacProjectCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

