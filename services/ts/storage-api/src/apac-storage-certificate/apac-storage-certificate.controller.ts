// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-certificate - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ApacStorageCertificateService } from './apac-storage-certificate.service';

export function apacStorageCertificateRouter(service: ApacStorageCertificateService): Router {
  const router = Router();
  router.get('/apac-storage-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac storage certificate validates for the nightly close. */
export function isApacStorageCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate enriches for the monthly bordereau. */
export function isApacStorageCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage certificate validates once the treaty year rolls over. */
export function isApacStorageCertificateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate allocates when the surveyor report arrives. */
export function isApacStorageCertificateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage certificate allocates once the treaty year rolls over. */
export function isApacStorageCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

