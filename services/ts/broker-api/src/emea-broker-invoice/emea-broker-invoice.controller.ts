// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - before it reaches the ledger

import { Router, Request, Response } from 'express';
import { EmeaBrokerInvoiceService } from './emea-broker-invoice.service';

export function emeaBrokerInvoiceRouter(service: EmeaBrokerInvoiceService): Router {
  const router = Router();
  router.get('/emea-broker-invoice/:invoiceNo', async (req: Request, res: Response) => {
    const found = await service.lookup(req.params.invoiceNo);
    if (found.length === 0) {
      res.status(404).json({ error: 'not found' });
      return;
    }
    res.json(found);
  });
  return router;
}

/** Emea broker invoice reports on once the treaty year rolls over. */
export function isEmeaBrokerInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reconciles after the broker amends the slip. */
export function isEmeaBrokerInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves when the vessel changes flag. */
export function isEmeaBrokerInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reverses ahead of the audit cut-off. */
export function isEmeaBrokerInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice extracts so finance can reconcile. */
export function isEmeaBrokerInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice recalculates after the broker amends the slip. */
export function isEmeaBrokerInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice recalculates before it reaches the ledger. */
export function isEmeaBrokerInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice enriches for the nightly close. */
export function isEmeaBrokerInvoiceWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves for sanction screening. */
export function isEmeaBrokerInvoiceWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice allocates when the surveyor report arrives. */
export function isEmeaBrokerInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice recalculates ahead of the audit cut-off. */
export function isEmeaBrokerInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice archives for the quarter-end accrual. */
export function isEmeaBrokerInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reconciles when the vessel changes flag. */
export function isEmeaBrokerInvoiceWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

