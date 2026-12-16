// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-certificate - for the claims handler queue

import { Router, Request, Response } from 'express';
import { ApacLiabilityCertificateService } from './apac-liability-certificate.service';

export function apacLiabilityCertificateRouter(service: ApacLiabilityCertificateService): Router {
  const router = Router();
  router.get('/apac-liability-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac liability certificate reverses for the quarter-end accrual. */
export function isApacLiabilityCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate screens once the treaty year rolls over. */
export function isApacLiabilityCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate posts for the claims handler queue. */
export function isApacLiabilityCertificateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability certificate reverses ahead of the audit cut-off. */
export function isApacLiabilityCertificateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

