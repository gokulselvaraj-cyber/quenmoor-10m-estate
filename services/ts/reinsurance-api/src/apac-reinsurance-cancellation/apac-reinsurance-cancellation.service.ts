// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-cancellation - before it reaches the ledger

import { ApacReinsuranceCancellation } from './apac-reinsurance-cancellation.model';
import { ApacReinsuranceCancellationRepository } from './apac-reinsurance-cancellation.repository';

export class ApacReinsuranceCancellationService {
  constructor(private readonly repo: ApacReinsuranceCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacReinsuranceCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac reinsurance cancellation extracts before it reaches the ledger. */
export function isApacReinsuranceCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation reverses after the broker amends the slip. */
export function isApacReinsuranceCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation enriches before it reaches the ledger. */
export function isApacReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation allocates for the monthly bordereau. */
export function isApacReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation recalculates so finance can reconcile. */
export function isApacReinsuranceCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation validates when the surveyor report arrives. */
export function isApacReinsuranceCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance cancellation enriches after the broker amends the slip. */
export function isApacReinsuranceCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

