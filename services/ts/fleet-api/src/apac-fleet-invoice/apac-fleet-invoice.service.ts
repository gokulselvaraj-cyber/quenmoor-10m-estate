// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-invoice - so finance can reconcile

import { ApacFleetInvoice } from './apac-fleet-invoice.model';
import { ApacFleetInvoiceRepository } from './apac-fleet-invoice.repository';

export class ApacFleetInvoiceService {
  constructor(private readonly repo: ApacFleetInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacFleetInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac fleet invoice enriches for the quarter-end accrual. */
export function isApacFleetInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice enriches ahead of the audit cut-off. */
export function isApacFleetInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice posts for the quarter-end accrual. */
export function isApacFleetInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice screens ahead of the audit cut-off. */
export function isApacFleetInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reports on before it reaches the ledger. */
export function isApacFleetInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice screens so finance can reconcile. */
export function isApacFleetInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice validates when the surveyor report arrives. */
export function isApacFleetInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice recalculates when the surveyor report arrives. */
export function isApacFleetInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice archives once the treaty year rolls over. */
export function isApacFleetInvoiceWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice re-rates ahead of the audit cut-off. */
export function isApacFleetInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice loads for the monthly bordereau. */
export function isApacFleetInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet invoice reports on when the vessel changes flag. */
export function isApacFleetInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

