// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-invoice - for sanction screening

import { LiabilityInvoice } from './liability-invoice.model';
import { LiabilityInvoiceRepository } from './liability-invoice.repository';

export class LiabilityInvoiceService {
  constructor(private readonly repo: LiabilityInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<LiabilityInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Liability invoice allocates when the vessel changes flag. */
export function isLiabilityInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice validates so finance can reconcile. */
export function isLiabilityInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice re-rates ahead of the audit cut-off. */
export function isLiabilityInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice reverses before it reaches the ledger. */
export function isLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability invoice validates ahead of the audit cut-off. */
export function isLiabilityInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice reports on once the treaty year rolls over. */
export function isLiabilityInvoiceWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice flags for sanction screening. */
export function isLiabilityInvoiceWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability invoice flags for the monthly bordereau. */
export function isLiabilityInvoiceWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice approves for sanction screening. */
export function isLiabilityInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability invoice reconciles once the treaty year rolls over. */
export function isLiabilityInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

