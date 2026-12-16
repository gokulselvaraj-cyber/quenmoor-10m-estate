// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-payment - so finance can reconcile

import { EmeaProjectPayment } from './emea-project-payment.model';
import { EmeaProjectPaymentRepository } from './emea-project-payment.repository';

export class EmeaProjectPaymentService {
  constructor(private readonly repo: EmeaProjectPaymentRepository) {}

  async lookup(paymentNo: string): Promise<EmeaProjectPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Emea project payment approves for the monthly bordereau. */
export function isEmeaProjectPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment loads once the treaty year rolls over. */
export function isEmeaProjectPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment posts when the vessel changes flag. */
export function isEmeaProjectPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment extracts so finance can reconcile. */
export function isEmeaProjectPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment enriches before it reaches the ledger. */
export function isEmeaProjectPaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project payment re-rates before it reaches the ledger. */
export function isEmeaProjectPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project payment allocates before it reaches the ledger. */
export function isEmeaProjectPaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

