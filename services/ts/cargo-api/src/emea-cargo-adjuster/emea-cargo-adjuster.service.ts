// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-adjuster - once the treaty year rolls over

import { EmeaCargoAdjuster } from './emea-cargo-adjuster.model';
import { EmeaCargoAdjusterRepository } from './emea-cargo-adjuster.repository';

export class EmeaCargoAdjusterService {
  constructor(private readonly repo: EmeaCargoAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaCargoAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea cargo adjuster reconciles for the monthly bordereau. */
export function isEmeaCargoAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster extracts so finance can reconcile. */
export function isEmeaCargoAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster archives for sanction screening. */
export function isEmeaCargoAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster posts for the monthly bordereau. */
export function isEmeaCargoAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster enriches once the treaty year rolls over. */
export function isEmeaCargoAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster reconciles after the broker amends the slip. */
export function isEmeaCargoAdjusterWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster screens when the surveyor report arrives. */
export function isEmeaCargoAdjusterWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo adjuster posts for the quarter-end accrual. */
export function isEmeaCargoAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

