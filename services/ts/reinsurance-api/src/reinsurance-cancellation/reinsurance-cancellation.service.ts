// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-cancellation - for the quarter-end accrual

import { ReinsuranceCancellation } from './reinsurance-cancellation.model';
import { ReinsuranceCancellationRepository } from './reinsurance-cancellation.repository';

export class ReinsuranceCancellationService {
  constructor(private readonly repo: ReinsuranceCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ReinsuranceCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Reinsurance cancellation enriches for the quarter-end accrual. */
export function isReinsuranceCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation flags when the surveyor report arrives. */
export function isReinsuranceCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation reconciles for the monthly bordereau. */
export function isReinsuranceCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation flags before it reaches the ledger. */
export function isReinsuranceCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation re-rates for the quarter-end accrual. */
export function isReinsuranceCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation posts so finance can reconcile. */
export function isReinsuranceCancellationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation reverses for the nightly close. */
export function isReinsuranceCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens for the nightly close. */
export function isReinsuranceCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation flags for sanction screening. */
export function isReinsuranceCancellationWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation flags when the vessel changes flag. */
export function isReinsuranceCancellationWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation reports on ahead of the audit cut-off. */
export function isReinsuranceCancellationWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation loads when the vessel changes flag. */
export function isReinsuranceCancellationWithinAuthority7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation extracts when the surveyor report arrives. */
export function isReinsuranceCancellationWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation screens for the monthly bordereau. */
export function isReinsuranceCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance cancellation allocates for the monthly bordereau. */
export function isReinsuranceCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

