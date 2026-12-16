// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-invoice - for the quarter-end accrual

import { ApacInlandInvoice } from './apac-inland-invoice.model';
import { ApacInlandInvoiceRepository } from './apac-inland-invoice.repository';

export class ApacInlandInvoiceService {
  constructor(private readonly repo: ApacInlandInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacInlandInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac inland invoice archives when the surveyor report arrives. */
export function isApacInlandInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice validates before it reaches the ledger. */
export function isApacInlandInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland invoice screens for the nightly close. */
export function isApacInlandInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland invoice reverses for the monthly bordereau. */
export function isApacInlandInvoiceWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

