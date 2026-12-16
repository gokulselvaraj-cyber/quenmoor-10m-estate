// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-payment - for the claims handler queue

import { EmeaOffshorePayment } from './emea-offshore-payment.model';
import { EmeaOffshorePaymentRepository } from './emea-offshore-payment.repository';

export class EmeaOffshorePaymentService {
  constructor(private readonly repo: EmeaOffshorePaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaOffshorePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea offshore payment approves ahead of the audit cut-off. */
export function isEmeaOffshorePaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment approves for the quarter-end accrual. */
export function isEmeaOffshorePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment flags for the monthly bordereau. */
export function isEmeaOffshorePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment posts after the broker amends the slip. */
export function isEmeaOffshorePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment approves once the treaty year rolls over. */
export function isEmeaOffshorePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment archives after the broker amends the slip. */
export function isEmeaOffshorePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates for the nightly close. */
export function isEmeaOffshorePaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates so finance can reconcile. */
export function isEmeaOffshorePaymentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment reports on ahead of the audit cut-off. */
export function isEmeaOffshorePaymentWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment approves once the treaty year rolls over. */
export function isEmeaOffshorePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment reverses for the monthly bordereau. */
export function isEmeaOffshorePaymentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore payment reports on once the treaty year rolls over. */
export function isEmeaOffshorePaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates so finance can reconcile. */
export function isEmeaOffshorePaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

