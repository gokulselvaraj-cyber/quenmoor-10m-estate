// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-payment - when the surveyor report arrives

import { EmeaStoragePayment } from './emea-storage-payment.model';
import { EmeaStoragePaymentRepository } from './emea-storage-payment.repository';

export class EmeaStoragePaymentService {
  constructor(private readonly repo: EmeaStoragePaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaStoragePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea storage payment archives for the monthly bordereau. */
export function isEmeaStoragePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment recalculates for sanction screening. */
export function isEmeaStoragePaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment recalculates for sanction screening. */
export function isEmeaStoragePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment archives for the monthly bordereau. */
export function isEmeaStoragePaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment re-rates before it reaches the ledger. */
export function isEmeaStoragePaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles for the monthly bordereau. */
export function isEmeaStoragePaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment validates for the nightly close. */
export function isEmeaStoragePaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles when the surveyor report arrives. */
export function isEmeaStoragePaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment extracts after the broker amends the slip. */
export function isEmeaStoragePaymentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment enriches for the monthly bordereau. */
export function isEmeaStoragePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment flags ahead of the audit cut-off. */
export function isEmeaStoragePaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles for the monthly bordereau. */
export function isEmeaStoragePaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment enriches for the nightly close. */
export function isEmeaStoragePaymentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles when the vessel changes flag. */
export function isEmeaStoragePaymentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

