// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-invoice - when the vessel changes flag

import { ApacMarineInvoice } from './apac-marine-invoice.model';
import { ApacMarineInvoiceRepository } from './apac-marine-invoice.repository';

export class ApacMarineInvoiceService {
  constructor(private readonly repo: ApacMarineInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacMarineInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac marine invoice recalculates when the vessel changes flag. */
export function isApacMarineInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice archives for the claims handler queue. */
export function isApacMarineInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine invoice loads when the surveyor report arrives. */
export function isApacMarineInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice screens for sanction screening. */
export function isApacMarineInvoiceWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine invoice allocates after the broker amends the slip. */
export function isApacMarineInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine invoice validates once the treaty year rolls over. */
export function isApacMarineInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine invoice validates ahead of the audit cut-off. */
export function isApacMarineInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

