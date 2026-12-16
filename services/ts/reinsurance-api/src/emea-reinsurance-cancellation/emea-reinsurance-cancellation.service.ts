// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-cancellation - for the monthly bordereau

import { EmeaReinsuranceCancellation } from './emea-reinsurance-cancellation.model';
import { EmeaReinsuranceCancellationRepository } from './emea-reinsurance-cancellation.repository';

export class EmeaReinsuranceCancellationService {
  constructor(private readonly repo: EmeaReinsuranceCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaReinsuranceCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea reinsurance cancellation screens ahead of the audit cut-off. */
export function isEmeaReinsuranceCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation loads when the surveyor report arrives. */
export function isEmeaReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation reverses after the broker amends the slip. */
export function isEmeaReinsuranceCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation screens once the treaty year rolls over. */
export function isEmeaReinsuranceCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation validates so finance can reconcile. */
export function isEmeaReinsuranceCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation loads for the nightly close. */
export function isEmeaReinsuranceCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation recalculates when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation validates for the quarter-end accrual. */
export function isEmeaReinsuranceCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation loads when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance cancellation posts when the vessel changes flag. */
export function isEmeaReinsuranceCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

