// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-manifest - for the claims handler queue

import { EmeaMarineManifest } from './emea-marine-manifest.model';
import { EmeaMarineManifestRepository } from './emea-marine-manifest.repository';

export class EmeaMarineManifestService {
  constructor(private readonly repo: EmeaMarineManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaMarineManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea marine manifest extracts when the surveyor report arrives. */
export function isEmeaMarineManifestWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest extracts so finance can reconcile. */
export function isEmeaMarineManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest enriches once the treaty year rolls over. */
export function isEmeaMarineManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest posts for sanction screening. */
export function isEmeaMarineManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest flags once the treaty year rolls over. */
export function isEmeaMarineManifestWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest approves for the claims handler queue. */
export function isEmeaMarineManifestWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest reverses before it reaches the ledger. */
export function isEmeaMarineManifestWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine manifest recalculates for the monthly bordereau. */
export function isEmeaMarineManifestWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine manifest re-rates so finance can reconcile. */
export function isEmeaMarineManifestWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine manifest flags for the nightly close. */
export function isEmeaMarineManifestWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

