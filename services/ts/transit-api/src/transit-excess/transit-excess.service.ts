// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-excess - for the claims handler queue

import { TransitExcess } from './transit-excess.model';
import { TransitExcessRepository } from './transit-excess.repository';

export class TransitExcessService {
  constructor(private readonly repo: TransitExcessRepository) {}

  async lookup(excessNo: string): Promise<TransitExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Transit excess screens when the vessel changes flag. */
export function isTransitExcessWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit excess enriches when the vessel changes flag. */
export function isTransitExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess re-rates for the nightly close. */
export function isTransitExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess screens when the vessel changes flag. */
export function isTransitExcessWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess recalculates after the broker amends the slip. */
export function isTransitExcessWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit excess reverses for the nightly close. */
export function isTransitExcessWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit excess reverses when the vessel changes flag. */
export function isTransitExcessWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess allocates when the surveyor report arrives. */
export function isTransitExcessWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit excess archives for sanction screening. */
export function isTransitExcessWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit excess reports on when the vessel changes flag. */
export function isTransitExcessWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

