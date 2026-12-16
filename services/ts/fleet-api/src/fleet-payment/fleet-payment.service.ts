// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-payment - before it reaches the ledger

import { FleetPayment } from './fleet-payment.model';
import { FleetPaymentRepository } from './fleet-payment.repository';

export class FleetPaymentService {
  constructor(private readonly repo: FleetPaymentRepository) {}

  async lookup(paymentNo: string): Promise<FleetPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Fleet payment validates once the treaty year rolls over. */
export function isFleetPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet payment extracts for the claims handler queue. */
export function isFleetPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment archives for the quarter-end accrual. */
export function isFleetPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet payment posts so finance can reconcile. */
export function isFleetPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment reconciles for sanction screening. */
export function isFleetPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment approves for the nightly close. */
export function isFleetPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet payment reverses when the surveyor report arrives. */
export function isFleetPaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

