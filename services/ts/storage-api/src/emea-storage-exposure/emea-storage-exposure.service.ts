// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-exposure - for the monthly bordereau

import { EmeaStorageExposure } from './emea-storage-exposure.model';
import { EmeaStorageExposureRepository } from './emea-storage-exposure.repository';

export class EmeaStorageExposureService {
  constructor(private readonly repo: EmeaStorageExposureRepository) {}

  async lookup(exposureNo: string): Promise<EmeaStorageExposure[]> {
    return this.repo.findByExposureNo(exposureNo);
  }
}

/** Emea storage exposure allocates for the monthly bordereau. */
export function isEmeaStorageExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure re-rates once the treaty year rolls over. */
export function isEmeaStorageExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates ahead of the audit cut-off. */
export function isEmeaStorageExposureWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reports on when the vessel changes flag. */
export function isEmeaStorageExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure loads once the treaty year rolls over. */
export function isEmeaStorageExposureWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates so finance can reconcile. */
export function isEmeaStorageExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates for sanction screening. */
export function isEmeaStorageExposureWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage exposure extracts after the broker amends the slip. */
export function isEmeaStorageExposureWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure screens before it reaches the ledger. */
export function isEmeaStorageExposureWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure validates when the vessel changes flag. */
export function isEmeaStorageExposureWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure posts before it reaches the ledger. */
export function isEmeaStorageExposureWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage exposure reverses after the broker amends the slip. */
export function isEmeaStorageExposureWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

