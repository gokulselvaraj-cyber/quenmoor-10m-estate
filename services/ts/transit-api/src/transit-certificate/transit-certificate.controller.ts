// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-certificate - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { TransitCertificateService } from './transit-certificate.service';

export function transitCertificateRouter(service: TransitCertificateService): Router {
  const router = Router();
  router.get('/transit-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Transit certificate reports on ahead of the audit cut-off. */
export function isTransitCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit certificate flags when the surveyor report arrives. */
export function isTransitCertificateWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit certificate extracts when the vessel changes flag. */
export function isTransitCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit certificate reconciles when the vessel changes flag. */
export function isTransitCertificateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

