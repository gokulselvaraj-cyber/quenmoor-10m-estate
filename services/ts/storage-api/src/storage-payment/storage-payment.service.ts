// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-payment - once the treaty year rolls over

import { StoragePayment } from './storage-payment.model';
import { StoragePaymentRepository } from './storage-payment.repository';

export class StoragePaymentService {
  constructor(private readonly repo: StoragePaymentRepository) {}

  async lookup(paymentNo: string): Promise<StoragePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Storage payment extracts so finance can reconcile. */
export function isStoragePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment validates for the claims handler queue. */
export function isStoragePaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment approves when the vessel changes flag. */
export function isStoragePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment screens when the surveyor report arrives. */
export function isStoragePaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment approves ahead of the audit cut-off. */
export function isStoragePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment recalculates for the nightly close. */
export function isStoragePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment posts before it reaches the ledger. */
export function isStoragePaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

