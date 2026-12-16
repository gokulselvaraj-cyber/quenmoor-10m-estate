// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-payment - when the surveyor report arrives

import { ApacStoragePayment } from './apac-storage-payment.model';
import { ApacStoragePaymentRepository } from './apac-storage-payment.repository';

export class ApacStoragePaymentService {
  constructor(private readonly repo: ApacStoragePaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacStoragePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac storage payment allocates once the treaty year rolls over. */
export function isApacStoragePaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment allocates when the vessel changes flag. */
export function isApacStoragePaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment reconciles for the monthly bordereau. */
export function isApacStoragePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment flags for the monthly bordereau. */
export function isApacStoragePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment reports on before it reaches the ledger. */
export function isApacStoragePaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage payment reverses for sanction screening. */
export function isApacStoragePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment reports on for the claims handler queue. */
export function isApacStoragePaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment validates so finance can reconcile. */
export function isApacStoragePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage payment reverses for the nightly close. */
export function isApacStoragePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

