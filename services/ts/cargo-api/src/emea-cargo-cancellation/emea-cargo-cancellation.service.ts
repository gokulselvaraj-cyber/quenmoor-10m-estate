// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-cancellation - for the quarter-end accrual

import { EmeaCargoCancellation } from './emea-cargo-cancellation.model';
import { EmeaCargoCancellationRepository } from './emea-cargo-cancellation.repository';

export class EmeaCargoCancellationService {
  constructor(private readonly repo: EmeaCargoCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaCargoCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea cargo cancellation recalculates after the broker amends the slip. */
export function isEmeaCargoCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation reports on after the broker amends the slip. */
export function isEmeaCargoCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation validates for sanction screening. */
export function isEmeaCargoCancellationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo cancellation allocates when the vessel changes flag. */
export function isEmeaCargoCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

