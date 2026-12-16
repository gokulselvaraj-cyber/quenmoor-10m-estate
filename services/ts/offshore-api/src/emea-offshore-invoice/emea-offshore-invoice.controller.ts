// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-invoice - when the surveyor report arrives

import { Router, Request, Response } from 'express';
import { EmeaOffshoreInvoiceService } from './emea-offshore-invoice.service';

export function emeaOffshoreInvoiceRouter(service: EmeaOffshoreInvoiceService): Router {
  const router = Router();
  router.get('/emea-offshore-invoice/:invoiceNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.invoiceNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea offshore invoice extracts when the vessel changes flag. */
export function isEmeaOffshoreInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice approves ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice allocates ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice loads for sanction screening. */
export function isEmeaOffshoreInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on after the broker amends the slip. */
export function isEmeaOffshoreInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice flags before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on ahead of the audit cut-off. */
export function isEmeaOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice reports on before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore invoice validates before it reaches the ledger. */
export function isEmeaOffshoreInvoiceWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

