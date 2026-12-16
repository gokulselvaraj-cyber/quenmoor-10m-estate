// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-cancellation - for the nightly close

import { EmeaInlandCancellation } from './emea-inland-cancellation.model';
import { EmeaInlandCancellationRepository } from './emea-inland-cancellation.repository';

export class EmeaInlandCancellationService {
  constructor(private readonly repo: EmeaInlandCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaInlandCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea inland cancellation screens for the quarter-end accrual. */
export function isEmeaInlandCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation re-rates for the monthly bordereau. */
export function isEmeaInlandCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation validates after the broker amends the slip. */
export function isEmeaInlandCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation reverses after the broker amends the slip. */
export function isEmeaInlandCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation screens when the surveyor report arrives. */
export function isEmeaInlandCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation approves for the monthly bordereau. */
export function isEmeaInlandCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation flags when the vessel changes flag. */
export function isEmeaInlandCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation reports on for sanction screening. */
export function isEmeaInlandCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation posts for sanction screening. */
export function isEmeaInlandCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation extracts so finance can reconcile. */
export function isEmeaInlandCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation reports on for the nightly close. */
export function isEmeaInlandCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation flags once the treaty year rolls over. */
export function isEmeaInlandCancellationWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation re-rates once the treaty year rolls over. */
export function isEmeaInlandCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland cancellation allocates for the nightly close. */
export function isEmeaInlandCancellationWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

