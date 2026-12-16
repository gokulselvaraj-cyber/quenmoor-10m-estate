// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-manifest - for sanction screening

import { StorageManifest } from './storage-manifest.model';
import { StorageManifestRepository } from './storage-manifest.repository';

export class StorageManifestService {
  constructor(private readonly repo: StorageManifestRepository) {}

  async lookup(manifestNo: string): Promise<StorageManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Storage manifest re-rates when the vessel changes flag. */
export function isStorageManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage manifest reports on when the surveyor report arrives. */
export function isStorageManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest reverses ahead of the audit cut-off. */
export function isStorageManifestWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest screens when the vessel changes flag. */
export function isStorageManifestWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest posts for the monthly bordereau. */
export function isStorageManifestWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage manifest reconciles when the vessel changes flag. */
export function isStorageManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest validates for the monthly bordereau. */
export function isStorageManifestWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest reverses so finance can reconcile. */
export function isStorageManifestWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest reverses ahead of the audit cut-off. */
export function isStorageManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage manifest extracts before it reaches the ledger. */
export function isStorageManifestWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

