// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-invoice - for the quarter-end accrual

import { ApacLiabilityInvoice } from './apac-liability-invoice.model';
import { ApacLiabilityInvoiceRepository } from './apac-liability-invoice.repository';

export class ApacLiabilityInvoiceService {
  constructor(private readonly repo: ApacLiabilityInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacLiabilityInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac liability invoice recalculates ahead of the audit cut-off. */
export function isApacLiabilityInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice loads for the monthly bordereau. */
export function isApacLiabilityInvoiceWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice loads when the vessel changes flag. */
export function isApacLiabilityInvoiceWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice flags after the broker amends the slip. */
export function isApacLiabilityInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice allocates before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice loads for the quarter-end accrual. */
export function isApacLiabilityInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice re-rates for the claims handler queue. */
export function isApacLiabilityInvoiceWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice validates ahead of the audit cut-off. */
export function isApacLiabilityInvoiceWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice posts when the vessel changes flag. */
export function isApacLiabilityInvoiceWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice enriches before it reaches the ledger. */
export function isApacLiabilityInvoiceWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability invoice enriches for the quarter-end accrual. */
export function isApacLiabilityInvoiceWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability invoice approves when the surveyor report arrives. */
export function isApacLiabilityInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice re-rates after the broker amends the slip. */
export function isApacLiabilityInvoiceWithinTolerance7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability invoice screens for sanction screening. */
export function isApacLiabilityInvoiceWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

