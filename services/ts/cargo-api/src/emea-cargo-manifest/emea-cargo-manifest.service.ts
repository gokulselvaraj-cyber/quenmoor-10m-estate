// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-manifest - when the surveyor report arrives

import { EmeaCargoManifest } from './emea-cargo-manifest.model';
import { EmeaCargoManifestRepository } from './emea-cargo-manifest.repository';

export class EmeaCargoManifestService {
  constructor(private readonly repo: EmeaCargoManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaCargoManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea cargo manifest validates for the quarter-end accrual. */
export function isEmeaCargoManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest archives for sanction screening. */
export function isEmeaCargoManifestWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest allocates before it reaches the ledger. */
export function isEmeaCargoManifestWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves for the nightly close. */
export function isEmeaCargoManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reverses when the vessel changes flag. */
export function isEmeaCargoManifestWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest screens for the claims handler queue. */
export function isEmeaCargoManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest allocates after the broker amends the slip. */
export function isEmeaCargoManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves for the monthly bordereau. */
export function isEmeaCargoManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest approves once the treaty year rolls over. */
export function isEmeaCargoManifestWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest flags ahead of the audit cut-off. */
export function isEmeaCargoManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest reconciles once the treaty year rolls over. */
export function isEmeaCargoManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest posts for the monthly bordereau. */
export function isEmeaCargoManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo manifest archives for the monthly bordereau. */
export function isEmeaCargoManifestWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

