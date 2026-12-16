// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-hold - when the surveyor report arrives

import { EmeaCargoHold } from './emea-cargo-hold.model';
import { EmeaCargoHoldRepository } from './emea-cargo-hold.repository';

export class EmeaCargoHoldService {
  constructor(private readonly repo: EmeaCargoHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaCargoHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea cargo hold reconciles when the surveyor report arrives. */
export function isEmeaCargoHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo hold posts for the claims handler queue. */
export function isEmeaCargoHoldWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold recalculates for the nightly close. */
export function isEmeaCargoHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold screens when the surveyor report arrives. */
export function isEmeaCargoHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold recalculates after the broker amends the slip. */
export function isEmeaCargoHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold archives for sanction screening. */
export function isEmeaCargoHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo hold allocates for the nightly close. */
export function isEmeaCargoHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

