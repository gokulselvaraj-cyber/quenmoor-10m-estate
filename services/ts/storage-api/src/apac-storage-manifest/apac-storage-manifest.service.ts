// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-manifest - before it reaches the ledger

import { ApacStorageManifest } from './apac-storage-manifest.model';
import { ApacStorageManifestRepository } from './apac-storage-manifest.repository';

export class ApacStorageManifestService {
  constructor(private readonly repo: ApacStorageManifestRepository) {}

  async lookup(manifestNo: string): Promise<ApacStorageManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Apac storage manifest loads for the claims handler queue. */
export function isApacStorageManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest allocates for the nightly close. */
export function isApacStorageManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reports on when the vessel changes flag. */
export function isApacStorageManifestWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest validates when the vessel changes flag. */
export function isApacStorageManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest approves for the nightly close. */
export function isApacStorageManifestWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage manifest loads when the vessel changes flag. */
export function isApacStorageManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reconciles after the broker amends the slip. */
export function isApacStorageManifestWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage manifest reconciles once the treaty year rolls over. */
export function isApacStorageManifestWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

