// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-payment - after the broker amends the slip

import { EmeaHullPayment } from './emea-hull-payment.model';
import { EmeaHullPaymentRepository } from './emea-hull-payment.repository';

export class EmeaHullPaymentService {
  constructor(private readonly repo: EmeaHullPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaHullPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea hull payment archives so finance can reconcile. */
export function isEmeaHullPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull payment approves once the treaty year rolls over. */
export function isEmeaHullPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment re-rates before it reaches the ledger. */
export function isEmeaHullPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull payment flags for the monthly bordereau. */
export function isEmeaHullPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

