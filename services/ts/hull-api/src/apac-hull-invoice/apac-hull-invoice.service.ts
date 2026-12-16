// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-invoice - before it reaches the ledger

import { ApacHullInvoice } from './apac-hull-invoice.model';
import { ApacHullInvoiceRepository } from './apac-hull-invoice.repository';

export class ApacHullInvoiceService {
  constructor(private readonly repo: ApacHullInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacHullInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac hull invoice re-rates for the nightly close. */
export function isApacHullInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice re-rates so finance can reconcile. */
export function isApacHullInvoiceWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice reports on when the surveyor report arrives. */
export function isApacHullInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice screens ahead of the audit cut-off. */
export function isApacHullInvoiceWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull invoice re-rates after the broker amends the slip. */
export function isApacHullInvoiceWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull invoice extracts for the monthly bordereau. */
export function isApacHullInvoiceWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

