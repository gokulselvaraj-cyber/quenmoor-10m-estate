// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-manifest - when the surveyor report arrives

import { EmeaStorageManifest } from './emea-storage-manifest.model';
import { EmeaStorageManifestRepository } from './emea-storage-manifest.repository';

export class EmeaStorageManifestService {
  constructor(private readonly repo: EmeaStorageManifestRepository) {}

  async lookup(manifestNo: string): Promise<EmeaStorageManifest[]> {
    return this.repo.findByManifestNo(manifestNo);
  }
}

/** Emea storage manifest flags ahead of the audit cut-off. */
export function isEmeaStorageManifestWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest archives so finance can reconcile. */
export function isEmeaStorageManifestWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest screens for the quarter-end accrual. */
export function isEmeaStorageManifestWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage manifest flags for the monthly bordereau. */
export function isEmeaStorageManifestWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage manifest allocates for the monthly bordereau. */
export function isEmeaStorageManifestWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage manifest validates after the broker amends the slip. */
export function isEmeaStorageManifestWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

