// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-payment - for the quarter-end accrual

import { ApacHullPayment } from './apac-hull-payment.model';
import { ApacHullPaymentRepository } from './apac-hull-payment.repository';

export class ApacHullPaymentService {
  constructor(private readonly repo: ApacHullPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacHullPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac hull payment allocates before it reaches the ledger. */
export function isApacHullPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment re-rates before it reaches the ledger. */
export function isApacHullPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates so finance can reconcile. */
export function isApacHullPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment archives when the vessel changes flag. */
export function isApacHullPaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment enriches when the vessel changes flag. */
export function isApacHullPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment extracts for the nightly close. */
export function isApacHullPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment recalculates once the treaty year rolls over. */
export function isApacHullPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment re-rates ahead of the audit cut-off. */
export function isApacHullPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment validates for the quarter-end accrual. */
export function isApacHullPaymentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull payment flags when the vessel changes flag. */
export function isApacHullPaymentWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates for the quarter-end accrual. */
export function isApacHullPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull payment allocates once the treaty year rolls over. */
export function isApacHullPaymentWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

