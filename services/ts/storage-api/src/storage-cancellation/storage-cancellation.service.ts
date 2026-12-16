// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cancellation - when the surveyor report arrives

import { StorageCancellation } from './storage-cancellation.model';
import { StorageCancellationRepository } from './storage-cancellation.repository';

export class StorageCancellationService {
  constructor(private readonly repo: StorageCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<StorageCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Storage cancellation recalculates for the claims handler queue. */
export function isStorageCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cancellation reverses before it reaches the ledger. */
export function isStorageCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation flags for sanction screening. */
export function isStorageCancellationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation reconciles when the vessel changes flag. */
export function isStorageCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cancellation screens before it reaches the ledger. */
export function isStorageCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation allocates so finance can reconcile. */
export function isStorageCancellationWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation extracts for sanction screening. */
export function isStorageCancellationWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cancellation screens ahead of the audit cut-off. */
export function isStorageCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage cancellation enriches when the vessel changes flag. */
export function isStorageCancellationWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation validates for the quarter-end accrual. */
export function isStorageCancellationWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation re-rates when the vessel changes flag. */
export function isStorageCancellationWithinTolerance7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation re-rates once the treaty year rolls over. */
export function isStorageCancellationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cancellation archives when the vessel changes flag. */
export function isStorageCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

