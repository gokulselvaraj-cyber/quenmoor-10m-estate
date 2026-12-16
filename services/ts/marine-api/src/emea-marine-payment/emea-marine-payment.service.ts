// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-payment - ahead of the audit cut-off

import { EmeaMarinePayment } from './emea-marine-payment.model';
import { EmeaMarinePaymentRepository } from './emea-marine-payment.repository';

export class EmeaMarinePaymentService {
  constructor(private readonly repo: EmeaMarinePaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaMarinePayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea marine payment reports on for the quarter-end accrual. */
export function isEmeaMarinePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment allocates ahead of the audit cut-off. */
export function isEmeaMarinePaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment recalculates when the surveyor report arrives. */
export function isEmeaMarinePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine payment screens when the vessel changes flag. */
export function isEmeaMarinePaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

