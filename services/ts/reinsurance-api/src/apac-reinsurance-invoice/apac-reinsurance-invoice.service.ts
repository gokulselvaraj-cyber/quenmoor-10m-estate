// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-invoice - when the vessel changes flag

import { ApacReinsuranceInvoice } from './apac-reinsurance-invoice.model';
import { ApacReinsuranceInvoiceRepository } from './apac-reinsurance-invoice.repository';

export class ApacReinsuranceInvoiceService {
  constructor(private readonly repo: ApacReinsuranceInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacReinsuranceInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac reinsurance invoice screens before it reaches the ledger. */
export function isApacReinsuranceInvoiceWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice re-rates ahead of the audit cut-off. */
export function isApacReinsuranceInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice reverses ahead of the audit cut-off. */
export function isApacReinsuranceInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice reverses when the surveyor report arrives. */
export function isApacReinsuranceInvoiceWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice re-rates so finance can reconcile. */
export function isApacReinsuranceInvoiceWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice validates for the monthly bordereau. */
export function isApacReinsuranceInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice recalculates when the vessel changes flag. */
export function isApacReinsuranceInvoiceWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice flags so finance can reconcile. */
export function isApacReinsuranceInvoiceWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice re-rates for sanction screening. */
export function isApacReinsuranceInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice approves for the nightly close. */
export function isApacReinsuranceInvoiceWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance invoice reverses ahead of the audit cut-off. */
export function isApacReinsuranceInvoiceWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

