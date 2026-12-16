// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-certificate - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { EmeaHullCertificateService } from './emea-hull-certificate.service';

export function emeaHullCertificateRouter(service: EmeaHullCertificateService): Router {
  const router = Router();
  router.get('/emea-hull-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea hull certificate loads for sanction screening. */
export function isEmeaHullCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate screens ahead of the audit cut-off. */
export function isEmeaHullCertificateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull certificate enriches for sanction screening. */
export function isEmeaHullCertificateWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate recalculates for the claims handler queue. */
export function isEmeaHullCertificateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull certificate flags so finance can reconcile. */
export function isEmeaHullCertificateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

