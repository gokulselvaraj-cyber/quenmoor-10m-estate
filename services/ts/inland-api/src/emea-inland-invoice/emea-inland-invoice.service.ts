// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-invoice - for sanction screening

import { EmeaInlandInvoice } from './emea-inland-invoice.model';
import { EmeaInlandInvoiceRepository } from './emea-inland-invoice.repository';

export class EmeaInlandInvoiceService {
  constructor(private readonly repo: EmeaInlandInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaInlandInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea inland invoice reports on once the treaty year rolls over. */
export function isEmeaInlandInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice flags before it reaches the ledger. */
export function isEmeaInlandInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice recalculates before it reaches the ledger. */
export function isEmeaInlandInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice re-rates for sanction screening. */
export function isEmeaInlandInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland invoice archives for the claims handler queue. */
export function isEmeaInlandInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland invoice allocates so finance can reconcile. */
export function isEmeaInlandInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland invoice archives when the surveyor report arrives. */
export function isEmeaInlandInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

