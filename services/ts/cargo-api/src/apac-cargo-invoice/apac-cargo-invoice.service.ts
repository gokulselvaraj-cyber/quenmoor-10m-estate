// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-invoice - for sanction screening

import { ApacCargoInvoice } from './apac-cargo-invoice.model';
import { ApacCargoInvoiceRepository } from './apac-cargo-invoice.repository';

export class ApacCargoInvoiceService {
  constructor(private readonly repo: ApacCargoInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacCargoInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac cargo invoice approves for the quarter-end accrual. */
export function isApacCargoInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice reconciles for the nightly close. */
export function isApacCargoInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice approves for the monthly bordereau. */
export function isApacCargoInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice loads after the broker amends the slip. */
export function isApacCargoInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice re-rates after the broker amends the slip. */
export function isApacCargoInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice screens after the broker amends the slip. */
export function isApacCargoInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice recalculates so finance can reconcile. */
export function isApacCargoInvoiceWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo invoice flags for the claims handler queue. */
export function isApacCargoInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

