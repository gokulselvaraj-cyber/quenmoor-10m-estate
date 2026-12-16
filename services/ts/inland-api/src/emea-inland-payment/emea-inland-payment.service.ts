// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-payment - once the treaty year rolls over

import { EmeaInlandPayment } from './emea-inland-payment.model';
import { EmeaInlandPaymentRepository } from './emea-inland-payment.repository';

export class EmeaInlandPaymentService {
  constructor(private readonly repo: EmeaInlandPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaInlandPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea inland payment flags before it reaches the ledger. */
export function isEmeaInlandPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment posts for the claims handler queue. */
export function isEmeaInlandPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment reverses ahead of the audit cut-off. */
export function isEmeaInlandPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment reports on when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates for sanction screening. */
export function isEmeaInlandPaymentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment loads when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment screens after the broker amends the slip. */
export function isEmeaInlandPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment enriches after the broker amends the slip. */
export function isEmeaInlandPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment validates when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates when the surveyor report arrives. */
export function isEmeaInlandPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

