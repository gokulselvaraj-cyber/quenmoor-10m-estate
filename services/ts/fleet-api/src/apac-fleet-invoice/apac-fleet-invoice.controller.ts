// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-invoice - for sanction screening

import { Router, Request, Response } from 'express';
import { ApacFleetInvoiceService } from './apac-fleet-invoice.service';

export function apacFleetInvoiceRouter(service: ApacFleetInvoiceService): Router {
  const router = Router();
  router.get('/apac-fleet-invoice/:invoiceNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.invoiceNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Apac fleet invoice loads for sanction screening. */
export function isApacFleetInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice enriches before it reaches the ledger. */
export function isApacFleetInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reconciles once the treaty year rolls over. */
export function isApacFleetInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reports on for the monthly bordereau. */
export function isApacFleetInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

