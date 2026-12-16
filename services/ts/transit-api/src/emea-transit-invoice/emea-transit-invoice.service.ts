// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-invoice - for the quarter-end accrual

import { EmeaTransitInvoice } from './emea-transit-invoice.model';
import { EmeaTransitInvoiceRepository } from './emea-transit-invoice.repository';

export class EmeaTransitInvoiceService {
  constructor(private readonly repo: EmeaTransitInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaTransitInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea transit invoice enriches for the quarter-end accrual. */
export function isEmeaTransitInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice approves when the surveyor report arrives. */
export function isEmeaTransitInvoiceWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice screens so finance can reconcile. */
export function isEmeaTransitInvoiceWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reports on after the broker amends the slip. */
export function isEmeaTransitInvoiceWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice recalculates before it reaches the ledger. */
export function isEmeaTransitInvoiceWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice approves after the broker amends the slip. */
export function isEmeaTransitInvoiceWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice reverses once the treaty year rolls over. */
export function isEmeaTransitInvoiceWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit invoice posts ahead of the audit cut-off. */
export function isEmeaTransitInvoiceWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice allocates once the treaty year rolls over. */
export function isEmeaTransitInvoiceWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit invoice extracts for sanction screening. */
export function isEmeaTransitInvoiceWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit invoice flags once the treaty year rolls over. */
export function isEmeaTransitInvoiceWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

