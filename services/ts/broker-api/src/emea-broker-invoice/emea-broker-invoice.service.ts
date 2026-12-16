// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-invoice - before it reaches the ledger

import { EmeaBrokerInvoice } from './emea-broker-invoice.model';
import { EmeaBrokerInvoiceRepository } from './emea-broker-invoice.repository';

export class EmeaBrokerInvoiceService {
  constructor(private readonly repo: EmeaBrokerInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaBrokerInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea broker invoice validates for sanction screening. */
export function isEmeaBrokerInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reconciles once the treaty year rolls over. */
export function isEmeaBrokerInvoiceWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice allocates for the monthly bordereau. */
export function isEmeaBrokerInvoiceWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker invoice screens when the vessel changes flag. */
export function isEmeaBrokerInvoiceWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker invoice re-rates before it reaches the ledger. */
export function isEmeaBrokerInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice reconciles before it reaches the ledger. */
export function isEmeaBrokerInvoiceWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker invoice approves after the broker amends the slip. */
export function isEmeaBrokerInvoiceWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

