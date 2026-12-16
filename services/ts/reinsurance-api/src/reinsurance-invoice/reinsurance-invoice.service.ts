// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-invoice - before it reaches the ledger

import { ReinsuranceInvoice } from './reinsurance-invoice.model';
import { ReinsuranceInvoiceRepository } from './reinsurance-invoice.repository';

export class ReinsuranceInvoiceService {
  constructor(private readonly repo: ReinsuranceInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ReinsuranceInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Reinsurance invoice validates once the treaty year rolls over. */
export function isReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice enriches for the monthly bordereau. */
export function isReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice archives ahead of the audit cut-off. */
export function isReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice extracts when the surveyor report arrives. */
export function isReinsuranceInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice approves for the nightly close. */
export function isReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice screens for the monthly bordereau. */
export function isReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice allocates once the treaty year rolls over. */
export function isReinsuranceInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice validates ahead of the audit cut-off. */
export function isReinsuranceInvoiceWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice reconciles so finance can reconcile. */
export function isReinsuranceInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance invoice screens for sanction screening. */
export function isReinsuranceInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

