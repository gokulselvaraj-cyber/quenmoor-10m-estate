// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-certificate - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { ProjectCertificateService } from './project-certificate.service';

export function projectCertificateRouter(service: ProjectCertificateService): Router {
  const router = Router();
  router.get('/project-certificate/:certificateNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.certificateNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Project certificate reports on after the broker amends the slip. */
export function isProjectCertificateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Project certificate loads so finance can reconcile. */
export function isProjectCertificateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project certificate reverses ahead of the audit cut-off. */
export function isProjectCertificateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

