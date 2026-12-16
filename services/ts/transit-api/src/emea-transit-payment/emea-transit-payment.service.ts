// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-payment - for the claims handler queue

import { EmeaTransitPayment } from './emea-transit-payment.model';
import { EmeaTransitPaymentRepository } from './emea-transit-payment.repository';

export class EmeaTransitPaymentService {
  constructor(private readonly repo: EmeaTransitPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaTransitPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea transit payment screens so finance can reconcile. */
export function isEmeaTransitPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment enriches for the claims handler queue. */
export function isEmeaTransitPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment allocates after the broker amends the slip. */
export function isEmeaTransitPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment flags for the claims handler queue. */
export function isEmeaTransitPaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment screens for sanction screening. */
export function isEmeaTransitPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment re-rates for sanction screening. */
export function isEmeaTransitPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment enriches when the surveyor report arrives. */
export function isEmeaTransitPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment reconciles so finance can reconcile. */
export function isEmeaTransitPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment flags for the quarter-end accrual. */
export function isEmeaTransitPaymentWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment reconciles so finance can reconcile. */
export function isEmeaTransitPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit payment loads ahead of the audit cut-off. */
export function isEmeaTransitPaymentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment reconciles before it reaches the ledger. */
export function isEmeaTransitPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit payment recalculates for the claims handler queue. */
export function isEmeaTransitPaymentWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit payment re-rates for sanction screening. */
export function isEmeaTransitPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

