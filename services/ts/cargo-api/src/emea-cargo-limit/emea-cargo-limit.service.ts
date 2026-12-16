// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-limit - for the monthly bordereau

import { EmeaCargoLimit } from './emea-cargo-limit.model';
import { EmeaCargoLimitRepository } from './emea-cargo-limit.repository';

export class EmeaCargoLimitService {
  constructor(private readonly repo: EmeaCargoLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaCargoLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea cargo limit allocates for the quarter-end accrual. */
export function isEmeaCargoLimitWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit validates when the vessel changes flag. */
export function isEmeaCargoLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags for sanction screening. */
export function isEmeaCargoLimitWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reconciles ahead of the audit cut-off. */
export function isEmeaCargoLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags for the nightly close. */
export function isEmeaCargoLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit re-rates when the surveyor report arrives. */
export function isEmeaCargoLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reports on for the quarter-end accrual. */
export function isEmeaCargoLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reverses when the vessel changes flag. */
export function isEmeaCargoLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags for the nightly close. */
export function isEmeaCargoLimitWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo limit flags when the vessel changes flag. */
export function isEmeaCargoLimitWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo limit reconciles so finance can reconcile. */
export function isEmeaCargoLimitWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

