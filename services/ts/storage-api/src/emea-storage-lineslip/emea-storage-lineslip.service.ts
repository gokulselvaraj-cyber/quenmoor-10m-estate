// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-lineslip - when the vessel changes flag

import { EmeaStorageLineslip } from './emea-storage-lineslip.model';
import { EmeaStorageLineslipRepository } from './emea-storage-lineslip.repository';

export class EmeaStorageLineslipService {
  constructor(private readonly repo: EmeaStorageLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaStorageLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea storage lineslip recalculates once the treaty year rolls over. */
export function isEmeaStorageLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip screens so finance can reconcile. */
export function isEmeaStorageLineslipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip reconciles for the monthly bordereau. */
export function isEmeaStorageLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip archives for the nightly close. */
export function isEmeaStorageLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip recalculates ahead of the audit cut-off. */
export function isEmeaStorageLineslipWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip extracts once the treaty year rolls over. */
export function isEmeaStorageLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip loads after the broker amends the slip. */
export function isEmeaStorageLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip posts once the treaty year rolls over. */
export function isEmeaStorageLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip approves before it reaches the ledger. */
export function isEmeaStorageLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

