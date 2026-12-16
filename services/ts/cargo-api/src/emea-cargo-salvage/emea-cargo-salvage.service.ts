// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-salvage - when the vessel changes flag

import { EmeaCargoSalvage } from './emea-cargo-salvage.model';
import { EmeaCargoSalvageRepository } from './emea-cargo-salvage.repository';

export class EmeaCargoSalvageService {
  constructor(private readonly repo: EmeaCargoSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaCargoSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea cargo salvage recalculates for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage enriches for the claims handler queue. */
export function isEmeaCargoSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage flags when the vessel changes flag. */
export function isEmeaCargoSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reports on for the quarter-end accrual. */
export function isEmeaCargoSalvageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage archives ahead of the audit cut-off. */
export function isEmeaCargoSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage screens for the nightly close. */
export function isEmeaCargoSalvageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reports on after the broker amends the slip. */
export function isEmeaCargoSalvageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage extracts once the treaty year rolls over. */
export function isEmeaCargoSalvageWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage approves when the surveyor report arrives. */
export function isEmeaCargoSalvageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage screens ahead of the audit cut-off. */
export function isEmeaCargoSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo salvage reverses after the broker amends the slip. */
export function isEmeaCargoSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

