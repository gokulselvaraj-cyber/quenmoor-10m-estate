// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-excess - for the quarter-end accrual

import { EmeaLiabilityExcess } from './emea-liability-excess.model';
import { EmeaLiabilityExcessRepository } from './emea-liability-excess.repository';

export class EmeaLiabilityExcessService {
  constructor(private readonly repo: EmeaLiabilityExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaLiabilityExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea liability excess flags for the claims handler queue. */
export function isEmeaLiabilityExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess recalculates when the vessel changes flag. */
export function isEmeaLiabilityExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess validates for the nightly close. */
export function isEmeaLiabilityExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability excess archives for the monthly bordereau. */
export function isEmeaLiabilityExcessWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability excess re-rates after the broker amends the slip. */
export function isEmeaLiabilityExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess extracts for the nightly close. */
export function isEmeaLiabilityExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability excess recalculates once the treaty year rolls over. */
export function isEmeaLiabilityExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

