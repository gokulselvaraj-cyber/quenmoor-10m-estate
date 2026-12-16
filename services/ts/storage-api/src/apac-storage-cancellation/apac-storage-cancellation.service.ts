// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-cancellation - for the quarter-end accrual

import { ApacStorageCancellation } from './apac-storage-cancellation.model';
import { ApacStorageCancellationRepository } from './apac-storage-cancellation.repository';

export class ApacStorageCancellationService {
  constructor(private readonly repo: ApacStorageCancellationRepository) {}

  async lookup(cancellationNo: string): Promise<ApacStorageCancellation[]> {
    return this.repo.findByCancellationNo(cancellationNo);
  }
}

/** Apac storage cancellation archives after the broker amends the slip. */
export function isApacStorageCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reports on so finance can reconcile. */
export function isApacStorageCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation enriches for the claims handler queue. */
export function isApacStorageCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation screens when the surveyor report arrives. */
export function isApacStorageCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation validates when the surveyor report arrives. */
export function isApacStorageCancellationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reverses before it reaches the ledger. */
export function isApacStorageCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reconciles once the treaty year rolls over. */
export function isApacStorageCancellationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation enriches so finance can reconcile. */
export function isApacStorageCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reconciles when the surveyor report arrives. */
export function isApacStorageCancellationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reverses when the surveyor report arrives. */
export function isApacStorageCancellationWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

