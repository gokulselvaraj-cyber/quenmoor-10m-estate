// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-accumulation - so finance can reconcile

import { OffshoreAccumulation } from './offshore-accumulation.model';
import { OffshoreAccumulationRepository } from './offshore-accumulation.repository';

export class OffshoreAccumulationService {
  constructor(private readonly repo: OffshoreAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<OffshoreAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Offshore accumulation screens for the claims handler queue. */
export function isOffshoreAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation posts for the nightly close. */
export function isOffshoreAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation posts so finance can reconcile. */
export function isOffshoreAccumulationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reports on for the nightly close. */
export function isOffshoreAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation extracts for the claims handler queue. */
export function isOffshoreAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation extracts so finance can reconcile. */
export function isOffshoreAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation screens for the nightly close. */
export function isOffshoreAccumulationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation flags after the broker amends the slip. */
export function isOffshoreAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation reverses for sanction screening. */
export function isOffshoreAccumulationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore accumulation posts when the vessel changes flag. */
export function isOffshoreAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore accumulation loads when the vessel changes flag. */
export function isOffshoreAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

