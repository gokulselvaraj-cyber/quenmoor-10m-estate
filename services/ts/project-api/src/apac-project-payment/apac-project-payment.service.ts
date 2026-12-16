// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-payment - so finance can reconcile

import { ApacProjectPayment } from './apac-project-payment.model';
import { ApacProjectPaymentRepository } from './apac-project-payment.repository';

export class ApacProjectPaymentService {
  constructor(private readonly repo: ApacProjectPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacProjectPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac project payment recalculates when the vessel changes flag. */
export function isApacProjectPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project payment archives so finance can reconcile. */
export function isApacProjectPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project payment re-rates once the treaty year rolls over. */
export function isApacProjectPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project payment approves for the claims handler queue. */
export function isApacProjectPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

