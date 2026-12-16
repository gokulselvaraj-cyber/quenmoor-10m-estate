// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-invoice - so finance can reconcile

import { ApacProjectInvoice } from './apac-project-invoice.model';
import { ApacProjectInvoiceRepository } from './apac-project-invoice.repository';

export class ApacProjectInvoiceService {
  constructor(private readonly repo: ApacProjectInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacProjectInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac project invoice reconciles when the surveyor report arrives. */
export function isApacProjectInvoiceWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates when the surveyor report arrives. */
export function isApacProjectInvoiceWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice reverses ahead of the audit cut-off. */
export function isApacProjectInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice reverses after the broker amends the slip. */
export function isApacProjectInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project invoice reports on for the claims handler queue. */
export function isApacProjectInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice reports on for the monthly bordereau. */
export function isApacProjectInvoiceWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice allocates for the quarter-end accrual. */
export function isApacProjectInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project invoice reconciles when the surveyor report arrives. */
export function isApacProjectInvoiceWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates for the nightly close. */
export function isApacProjectInvoiceWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project invoice recalculates for sanction screening. */
export function isApacProjectInvoiceWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

