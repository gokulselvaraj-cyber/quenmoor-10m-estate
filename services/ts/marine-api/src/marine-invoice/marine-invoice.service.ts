// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-invoice - for sanction screening

import { MarineInvoice } from './marine-invoice.model';
import { MarineInvoiceRepository } from './marine-invoice.repository';

export class MarineInvoiceService {
  constructor(private readonly repo: MarineInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<MarineInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Marine invoice recalculates ahead of the audit cut-off. */
export function isMarineInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine invoice recalculates for the quarter-end accrual. */
export function isMarineInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice flags before it reaches the ledger. */
export function isMarineInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine invoice reconciles so finance can reconcile. */
export function isMarineInvoiceWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine invoice screens for sanction screening. */
export function isMarineInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine invoice re-rates for the nightly close. */
export function isMarineInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine invoice reports on when the surveyor report arrives. */
export function isMarineInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

