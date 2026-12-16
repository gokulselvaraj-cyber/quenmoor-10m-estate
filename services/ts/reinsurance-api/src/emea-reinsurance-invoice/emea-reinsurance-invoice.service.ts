// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-invoice - for sanction screening

import { EmeaReinsuranceInvoice } from './emea-reinsurance-invoice.model';
import { EmeaReinsuranceInvoiceRepository } from './emea-reinsurance-invoice.repository';

export class EmeaReinsuranceInvoiceService {
  constructor(private readonly repo: EmeaReinsuranceInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaReinsuranceInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea reinsurance invoice approves when the surveyor report arrives. */
export function isEmeaReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice loads before it reaches the ledger. */
export function isEmeaReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice reconciles for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives for the claims handler queue. */
export function isEmeaReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance invoice archives after the broker amends the slip. */
export function isEmeaReinsuranceInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

