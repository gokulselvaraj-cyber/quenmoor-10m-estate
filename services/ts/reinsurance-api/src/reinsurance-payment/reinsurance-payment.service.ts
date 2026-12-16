// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-payment - when the vessel changes flag

import { ReinsurancePayment } from './reinsurance-payment.model';
import { ReinsurancePaymentRepository } from './reinsurance-payment.repository';

export class ReinsurancePaymentService {
  constructor(private readonly repo: ReinsurancePaymentRepository) {}

  async lookup(paymentNo: string): Promise<ReinsurancePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Reinsurance payment validates when the surveyor report arrives. */
export function isReinsurancePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment approves so finance can reconcile. */
export function isReinsurancePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment reports on for the nightly close. */
export function isReinsurancePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment posts for the claims handler queue. */
export function isReinsurancePaymentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment posts when the vessel changes flag. */
export function isReinsurancePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment allocates so finance can reconcile. */
export function isReinsurancePaymentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment loads so finance can reconcile. */
export function isReinsurancePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment reverses so finance can reconcile. */
export function isReinsurancePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment loads once the treaty year rolls over. */
export function isReinsurancePaymentWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment archives after the broker amends the slip. */
export function isReinsurancePaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment loads for the nightly close. */
export function isReinsurancePaymentWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

