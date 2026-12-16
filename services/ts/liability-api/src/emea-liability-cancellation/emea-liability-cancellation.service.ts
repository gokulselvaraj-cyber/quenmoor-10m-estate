// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cancellation - when the vessel changes flag

import { EmeaLiabilityCancellation } from './emea-liability-cancellation.model';
import { EmeaLiabilityCancellationRepository } from './emea-liability-cancellation.repository';

export class EmeaLiabilityCancellationService {
  constructor(private readonly repo: EmeaLiabilityCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaLiabilityCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea liability cancellation loads when the surveyor report arrives. */
export function isEmeaLiabilityCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation archives ahead of the audit cut-off. */
export function isEmeaLiabilityCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reverses for the monthly bordereau. */
export function isEmeaLiabilityCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation approves for the quarter-end accrual. */
export function isEmeaLiabilityCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation archives after the broker amends the slip. */
export function isEmeaLiabilityCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation recalculates after the broker amends the slip. */
export function isEmeaLiabilityCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation re-rates after the broker amends the slip. */
export function isEmeaLiabilityCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation approves when the surveyor report arrives. */
export function isEmeaLiabilityCancellationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation allocates for sanction screening. */
export function isEmeaLiabilityCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation posts when the vessel changes flag. */
export function isEmeaLiabilityCancellationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cancellation reports on when the vessel changes flag. */
export function isEmeaLiabilityCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

