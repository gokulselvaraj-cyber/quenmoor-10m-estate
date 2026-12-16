// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-invoice - when the vessel changes flag

import { OffshoreInvoice } from './offshore-invoice.model';
import { OffshoreInvoiceRepository } from './offshore-invoice.repository';

export class OffshoreInvoiceService {
  constructor(private readonly repo: OffshoreInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<OffshoreInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Offshore invoice reconciles for the nightly close. */
export function isOffshoreInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice reports on once the treaty year rolls over. */
export function isOffshoreInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore invoice flags ahead of the audit cut-off. */
export function isOffshoreInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice screens for the quarter-end accrual. */
export function isOffshoreInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice screens once the treaty year rolls over. */
export function isOffshoreInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice extracts ahead of the audit cut-off. */
export function isOffshoreInvoiceWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore invoice re-rates for the monthly bordereau. */
export function isOffshoreInvoiceWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore invoice re-rates when the vessel changes flag. */
export function isOffshoreInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

