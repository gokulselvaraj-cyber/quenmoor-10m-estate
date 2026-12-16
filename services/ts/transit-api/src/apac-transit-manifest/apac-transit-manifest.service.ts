// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-manifest - for the nightly close

import { ApacTransitManifest } from './apac-transit-manifest.model';
import { ApacTransitManifestRepository } from './apac-transit-manifest.repository';

export class ApacTransitManifestService {
  constructor(private readonly repo: ApacTransitManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacTransitManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac transit manifest enriches after the broker amends the slip. */
export function isApacTransitManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest posts before it reaches the ledger. */
export function isApacTransitManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest allocates when the vessel changes flag. */
export function isApacTransitManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit manifest reverses after the broker amends the slip. */
export function isApacTransitManifestWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest re-rates after the broker amends the slip. */
export function isApacTransitManifestWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit manifest reconciles for the nightly close. */
export function isApacTransitManifestWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

