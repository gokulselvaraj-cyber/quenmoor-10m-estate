// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-manifest - for the claims handler queue

import { InlandManifest } from './inland-manifest.model';
import { InlandManifestRepository } from './inland-manifest.repository';

export class InlandManifestService {
  constructor(private readonly repo: InlandManifestRepository) {}

  async lookup(manifestNo: string): Promise<InlandManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Inland manifest allocates after the broker amends the slip. */
export function isInlandManifestWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest archives for the nightly close. */
export function isInlandManifestWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland manifest approves for the quarter-end accrual. */
export function isInlandManifestWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland manifest reports on when the vessel changes flag. */
export function isInlandManifestWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland manifest loads before it reaches the ledger. */
export function isInlandManifestWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

