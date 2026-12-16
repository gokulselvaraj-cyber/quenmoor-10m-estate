// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-payment - when the surveyor report arrives

import { ApacTransitPayment } from './apac-transit-payment.model';
import { ApacTransitPaymentRepository } from './apac-transit-payment.repository';

export class ApacTransitPaymentService {
  constructor(private readonly repo: ApacTransitPaymentRepository) {}

  async lookup(paymentNo: string): Promise<ApacTransitPayment[]> {
    return this.repo.findByPaymentNo(paymentNo);
  }
}

/** Apac transit payment recalculates ahead of the audit cut-off. */
export function isApacTransitPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment posts ahead of the audit cut-off. */
export function isApacTransitPaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment loads for the claims handler queue. */
export function isApacTransitPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment extracts for sanction screening. */
export function isApacTransitPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment posts after the broker amends the slip. */
export function isApacTransitPaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit payment flags once the treaty year rolls over. */
export function isApacTransitPaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit payment approves so finance can reconcile. */
export function isApacTransitPaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment loads so finance can reconcile. */
export function isApacTransitPaymentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

