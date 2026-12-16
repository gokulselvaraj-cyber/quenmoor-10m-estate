// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-certificate - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacReinsuranceCertificateService } from './apac-reinsurance-certificate.service';

export function apacReinsuranceCertificateRouter(service: ApacReinsuranceCertificateService): Router {
  const router = Router();
  router.get('/apac-reinsurance-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance certificate archives for the quarter-end accrual. */
export function isApacReinsuranceCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reverses so finance can reconcile. */
export function isApacReinsuranceCertificateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reports on when the vessel changes flag. */
export function isApacReinsuranceCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate extracts after the broker amends the slip. */
export function isApacReinsuranceCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate reconciles ahead of the audit cut-off. */
export function isApacReinsuranceCertificateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate posts after the broker amends the slip. */
export function isApacReinsuranceCertificateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance certificate posts for the claims handler queue. */
export function isApacReinsuranceCertificateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

