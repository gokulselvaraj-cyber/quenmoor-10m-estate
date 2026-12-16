// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-certificate - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { MarineCertificateService } from './marine-certificate.service';

export function marineCertificateRouter(service: MarineCertificateService): Router {
  const router = Router();
  router.get('/marine-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Marine certificate approves ahead of the audit cut-off. */
export function isMarineCertificateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine certificate recalculates so finance can reconcile. */
export function isMarineCertificateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate posts for sanction screening. */
export function isMarineCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine certificate enriches so finance can reconcile. */
export function isMarineCertificateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

