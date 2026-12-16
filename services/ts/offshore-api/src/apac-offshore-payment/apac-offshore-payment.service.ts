// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-payment - when the vessel changes flag

import { ApacOffshorePayment } from './apac-offshore-payment.model';
import { ApacOffshorePaymentRepository } from './apac-offshore-payment.repository';

export class ApacOffshorePaymentService {
  constructor(private readonly repo: ApacOffshorePaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacOffshorePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac offshore payment validates before it reaches the ledger. */
export function isApacOffshorePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment extracts when the vessel changes flag. */
export function isApacOffshorePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment allocates for the quarter-end accrual. */
export function isApacOffshorePaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates before it reaches the ledger. */
export function isApacOffshorePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment enriches before it reaches the ledger. */
export function isApacOffshorePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment screens for the quarter-end accrual. */
export function isApacOffshorePaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment screens for sanction screening. */
export function isApacOffshorePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment extracts after the broker amends the slip. */
export function isApacOffshorePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment approves for the quarter-end accrual. */
export function isApacOffshorePaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment extracts for the monthly bordereau. */
export function isApacOffshorePaymentWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment loads for the monthly bordereau. */
export function isApacOffshorePaymentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates for the monthly bordereau. */
export function isApacOffshorePaymentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment extracts when the surveyor report arrives. */
export function isApacOffshorePaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates once the treaty year rolls over. */
export function isApacOffshorePaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reports on so finance can reconcile. */
export function isApacOffshorePaymentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment re-rates before it reaches the ledger. */
export function isApacOffshorePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

