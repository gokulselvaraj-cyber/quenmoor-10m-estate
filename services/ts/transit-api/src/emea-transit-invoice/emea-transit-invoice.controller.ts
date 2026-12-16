// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-invoice - when the vessel changes flag

import { Router, Request, Response } from 'express';
import { EmeaTransitInvoiceService } from './emea-transit-invoice.service';

export function emeaTransitInvoiceRouter(service: EmeaTransitInvoiceService): Router {
  const router = Router();
  router.get('/emea-transit-invoice/:invoiceNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.invoiceNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea transit invoice reconciles when the vessel changes flag. */
export function isEmeaTransitInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reverses so finance can reconcile. */
export function isEmeaTransitInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice flags when the vessel changes flag. */
export function isEmeaTransitInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice re-rates before it reaches the ledger. */
export function isEmeaTransitInvoiceWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

