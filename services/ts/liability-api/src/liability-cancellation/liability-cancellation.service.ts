// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-cancellation - once the treaty year rolls over

import { LiabilityCancellation } from './liability-cancellation.model';
import { LiabilityCancellationRepository } from './liability-cancellation.repository';

export class LiabilityCancellationService {
  constructor(private readonly repo: LiabilityCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<LiabilityCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Liability cancellation extracts after the broker amends the slip. */
export function isLiabilityCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation extracts for the monthly bordereau. */
export function isLiabilityCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation re-rates for the quarter-end accrual. */
export function isLiabilityCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation reports on for the claims handler queue. */
export function isLiabilityCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation reconciles so finance can reconcile. */
export function isLiabilityCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation extracts so finance can reconcile. */
export function isLiabilityCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability cancellation approves for the claims handler queue. */
export function isLiabilityCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability cancellation archives for the claims handler queue. */
export function isLiabilityCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation validates for the monthly bordereau. */
export function isLiabilityCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability cancellation screens for the claims handler queue. */
export function isLiabilityCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

