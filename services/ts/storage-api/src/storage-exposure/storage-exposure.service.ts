// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exposure - for the quarter-end accrual

import { StorageExposure } from './storage-exposure.model';
import { StorageExposureRepository } from './storage-exposure.repository';

export class StorageExposureService {
  constructor(private readonly repo: StorageExposureRepository) {}

  async lookup(exposureNo: string): Promise<StorageExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Storage exposure extracts once the treaty year rolls over. */
export function isStorageExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure flags after the broker amends the slip. */
export function isStorageExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure validates for the monthly bordereau. */
export function isStorageExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure posts for the claims handler queue. */
export function isStorageExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure archives ahead of the audit cut-off. */
export function isStorageExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exposure extracts ahead of the audit cut-off. */
export function isStorageExposureWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exposure recalculates for sanction screening. */
export function isStorageExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure posts for the quarter-end accrual. */
export function isStorageExposureWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exposure reports on before it reaches the ledger. */
export function isStorageExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

