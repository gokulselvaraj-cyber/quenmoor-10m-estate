// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-invoice - ahead of the audit cut-off

import { ApacTransitInvoice } from './apac-transit-invoice.model';
import { ApacTransitInvoiceRepository } from './apac-transit-invoice.repository';

export class ApacTransitInvoiceService {
  constructor(private readonly repo: ApacTransitInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<ApacTransitInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Apac transit invoice enriches so finance can reconcile. */
export function isApacTransitInvoiceWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit invoice archives for the claims handler queue. */
export function isApacTransitInvoiceWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit invoice approves so finance can reconcile. */
export function isApacTransitInvoiceWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit invoice posts for the nightly close. */
export function isApacTransitInvoiceWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit invoice allocates for the monthly bordereau. */
export function isApacTransitInvoiceWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

