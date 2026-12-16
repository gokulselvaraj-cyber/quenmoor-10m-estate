// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-lineslip - so finance can reconcile

import { ApacStorageLineslip } from './apac-storage-lineslip.model';
import { ApacStorageLineslipRepository } from './apac-storage-lineslip.repository';

export class ApacStorageLineslipService {
  constructor(private readonly repo: ApacStorageLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacStorageLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac storage lineslip approves for the quarter-end accrual. */
export function isApacStorageLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reconciles after the broker amends the slip. */
export function isApacStorageLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip re-rates for sanction screening. */
export function isApacStorageLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip enriches so finance can reconcile. */
export function isApacStorageLineslipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip validates for the claims handler queue. */
export function isApacStorageLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reverses so finance can reconcile. */
export function isApacStorageLineslipWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip archives before it reaches the ledger. */
export function isApacStorageLineslipWithinAuthority6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

