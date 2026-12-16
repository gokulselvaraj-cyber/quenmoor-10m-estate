// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-payment - so finance can reconcile

import { EmeaBrokerPayment } from './emea-broker-payment.model';
import { EmeaBrokerPaymentRepository } from './emea-broker-payment.repository';

export class EmeaBrokerPaymentService {
  constructor(private readonly repo: EmeaBrokerPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaBrokerPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea broker payment reports on after the broker amends the slip. */
export function isEmeaBrokerPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment reconciles when the surveyor report arrives. */
export function isEmeaBrokerPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment approves once the treaty year rolls over. */
export function isEmeaBrokerPaymentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment allocates ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment re-rates for the quarter-end accrual. */
export function isEmeaBrokerPaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment flags when the vessel changes flag. */
export function isEmeaBrokerPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment allocates for the monthly bordereau. */
export function isEmeaBrokerPaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment validates ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment loads ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment screens once the treaty year rolls over. */
export function isEmeaBrokerPaymentWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment extracts ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment extracts when the vessel changes flag. */
export function isEmeaBrokerPaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment approves ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment approves for the monthly bordereau. */
export function isEmeaBrokerPaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

