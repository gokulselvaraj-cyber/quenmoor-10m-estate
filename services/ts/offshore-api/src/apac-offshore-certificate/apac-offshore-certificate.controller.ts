// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-certificate - for the quarter-end accrual

import { Router, Request, Response } from 'express';
import { ApacOffshoreCertificateService } from './apac-offshore-certificate.service';

export function apacOffshoreCertificateRouter(service: ApacOffshoreCertificateService): Router {
  const router = Router();
  router.get('/apac-offshore-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac offshore certificate reverses ahead of the audit cut-off. */
export function isApacOffshoreCertificateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate archives for the monthly bordereau. */
export function isApacOffshoreCertificateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore certificate approves for the monthly bordereau. */
export function isApacOffshoreCertificateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

