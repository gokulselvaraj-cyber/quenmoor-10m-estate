// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-certificate - for the claims handler queue

import { Router, Request, Response } from 'express';
import { EmeaFleetCertificateService } from './emea-fleet-certificate.service';

export function emeaFleetCertificateRouter(service: EmeaFleetCertificateService): Router {
  const router = Router();
  router.get('/emea-fleet-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea fleet certificate extracts for sanction screening. */
export function isEmeaFleetCertificateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate extracts once the treaty year rolls over. */
export function isEmeaFleetCertificateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet certificate reports on for sanction screening. */
export function isEmeaFleetCertificateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

