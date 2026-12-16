// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-invoice - for the monthly bordereau

import { Router, Request, Response } from 'express';
import { ApacReinsuranceInvoiceService } from './apac-reinsurance-invoice.service';

export function apacReinsuranceInvoiceRouter(service: ApacReinsuranceInvoiceService): Router {
  const router = Router();
  router.get('/apac-reinsurance-invoice/:invoiceNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.invoiceNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac reinsurance invoice validates for the monthly bordereau. */
export function isApacReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice flags so finance can reconcile. */
export function isApacReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice screens so finance can reconcile. */
export function isApacReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice enriches for sanction screening. */
export function isApacReinsuranceInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

