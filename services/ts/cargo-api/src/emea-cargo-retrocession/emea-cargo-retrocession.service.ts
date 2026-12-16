// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-retrocession - once the treaty year rolls over

import { EmeaCargoRetrocession } from './emea-cargo-retrocession.model';
import { EmeaCargoRetrocessionRepository } from './emea-cargo-retrocession.repository';

export class EmeaCargoRetrocessionService {
  constructor(private readonly repo: EmeaCargoRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<EmeaCargoRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Emea cargo retrocession loads for sanction screening. */
export function isEmeaCargoRetrocessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession extracts for the nightly close. */
export function isEmeaCargoRetrocessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession re-rates before it reaches the ledger. */
export function isEmeaCargoRetrocessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession reports on after the broker amends the slip. */
export function isEmeaCargoRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession reconciles for the quarter-end accrual. */
export function isEmeaCargoRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession reconciles for the nightly close. */
export function isEmeaCargoRetrocessionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession posts ahead of the audit cut-off. */
export function isEmeaCargoRetrocessionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession loads when the vessel changes flag. */
export function isEmeaCargoRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo retrocession enriches when the surveyor report arrives. */
export function isEmeaCargoRetrocessionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

