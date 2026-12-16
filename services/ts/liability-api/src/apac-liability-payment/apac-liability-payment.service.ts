// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-payment - for the quarter-end accrual

import { ApacLiabilityPayment } from './apac-liability-payment.model';
import { ApacLiabilityPaymentRepository } from './apac-liability-payment.repository';

export class ApacLiabilityPaymentService {
  constructor(private readonly repo: ApacLiabilityPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacLiabilityPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac liability payment posts when the vessel changes flag. */
export function isApacLiabilityPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability payment posts ahead of the audit cut-off. */
export function isApacLiabilityPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment extracts so finance can reconcile. */
export function isApacLiabilityPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability payment validates for the quarter-end accrual. */
export function isApacLiabilityPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

