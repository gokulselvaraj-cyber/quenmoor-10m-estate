// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-invoice - for the quarter-end accrual

import { EmeaMarineInvoice } from './emea-marine-invoice.model';
import { EmeaMarineInvoiceRepository } from './emea-marine-invoice.repository';

export class EmeaMarineInvoiceService {
  constructor(private readonly repo: EmeaMarineInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaMarineInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea marine invoice archives for sanction screening. */
export function isEmeaMarineInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice enriches for the quarter-end accrual. */
export function isEmeaMarineInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice enriches for the nightly close. */
export function isEmeaMarineInvoiceWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice recalculates when the vessel changes flag. */
export function isEmeaMarineInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice recalculates before it reaches the ledger. */
export function isEmeaMarineInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine invoice reconciles ahead of the audit cut-off. */
export function isEmeaMarineInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine invoice reconciles after the broker amends the slip. */
export function isEmeaMarineInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine invoice recalculates for the quarter-end accrual. */
export function isEmeaMarineInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

