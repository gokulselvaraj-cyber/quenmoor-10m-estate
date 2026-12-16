// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-payment - before it reaches the ledger

import { EmeaReinsurancePayment } from './emea-reinsurance-payment.model';
import { EmeaReinsurancePaymentRepository } from './emea-reinsurance-payment.repository';

export class EmeaReinsurancePaymentService {
  constructor(private readonly repo: EmeaReinsurancePaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaReinsurancePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea reinsurance payment reverses so finance can reconcile. */
export function isEmeaReinsurancePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment allocates for the monthly bordereau. */
export function isEmeaReinsurancePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment validates for the claims handler queue. */
export function isEmeaReinsurancePaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment flags for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment extracts for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment reports on for the claims handler queue. */
export function isEmeaReinsurancePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment flags after the broker amends the slip. */
export function isEmeaReinsurancePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment approves once the treaty year rolls over. */
export function isEmeaReinsurancePaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment archives ahead of the audit cut-off. */
export function isEmeaReinsurancePaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment enriches after the broker amends the slip. */
export function isEmeaReinsurancePaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment extracts for the quarter-end accrual. */
export function isEmeaReinsurancePaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment allocates after the broker amends the slip. */
export function isEmeaReinsurancePaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance payment approves for the nightly close. */
export function isEmeaReinsurancePaymentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

