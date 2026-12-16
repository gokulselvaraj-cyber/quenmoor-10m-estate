// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-cancellation - for the nightly close

import { EmeaTransitCancellation } from './emea-transit-cancellation.model';
import { EmeaTransitCancellationRepository } from './emea-transit-cancellation.repository';

export class EmeaTransitCancellationService {
  constructor(private readonly repo: EmeaTransitCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<EmeaTransitCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Emea transit cancellation approves for the monthly bordereau. */
export function isEmeaTransitCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation posts when the vessel changes flag. */
export function isEmeaTransitCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation reports on when the vessel changes flag. */
export function isEmeaTransitCancellationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation reverses for the nightly close. */
export function isEmeaTransitCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation reconciles for the claims handler queue. */
export function isEmeaTransitCancellationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation loads once the treaty year rolls over. */
export function isEmeaTransitCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation flags for the quarter-end accrual. */
export function isEmeaTransitCancellationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation enriches when the vessel changes flag. */
export function isEmeaTransitCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation allocates when the vessel changes flag. */
export function isEmeaTransitCancellationWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation enriches when the vessel changes flag. */
export function isEmeaTransitCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation approves so finance can reconcile. */
export function isEmeaTransitCancellationWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation screens when the surveyor report arrives. */
export function isEmeaTransitCancellationWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation loads for the monthly bordereau. */
export function isEmeaTransitCancellationWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit cancellation recalculates after the broker amends the slip. */
export function isEmeaTransitCancellationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

