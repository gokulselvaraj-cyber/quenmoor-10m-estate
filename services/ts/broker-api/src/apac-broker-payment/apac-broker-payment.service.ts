// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-payment - ahead of the audit cut-off

import { ApacBrokerPayment } from './apac-broker-payment.model';
import { ApacBrokerPaymentRepository } from './apac-broker-payment.repository';

export class ApacBrokerPaymentService {
  constructor(private readonly repo: ApacBrokerPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacBrokerPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac broker payment reports on when the vessel changes flag. */
export function isApacBrokerPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment validates for the claims handler queue. */
export function isApacBrokerPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment recalculates for the monthly bordereau. */
export function isApacBrokerPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment allocates ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment posts before it reaches the ledger. */
export function isApacBrokerPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

