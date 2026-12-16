// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-invoice - for the claims handler queue

import { EmeaStorageInvoice } from './emea-storage-invoice.model';
import { EmeaStorageInvoiceRepository } from './emea-storage-invoice.repository';

export class EmeaStorageInvoiceService {
  constructor(private readonly repo: EmeaStorageInvoiceRepository) {}

  async lookup(invoiceNo: string): Promise<EmeaStorageInvoice[]> {
    return this.repo.findByInvoiceNo(invoiceNo);
  }
}

/** Emea storage invoice re-rates for the nightly close. */
export function isEmeaStorageInvoiceWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage invoice reverses for the monthly bordereau. */
export function isEmeaStorageInvoiceWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage invoice enriches so finance can reconcile. */
export function isEmeaStorageInvoiceWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage invoice reverses so finance can reconcile. */
export function isEmeaStorageInvoiceWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

