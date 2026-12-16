// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-renewal - for the quarter-end accrual

import { ApacStorageRenewal } from './apac-storage-renewal.model';
import { ApacStorageRenewalRepository } from './apac-storage-renewal.repository';

export class ApacStorageRenewalService {
  constructor(private readonly repo: ApacStorageRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacStorageRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac storage renewal re-rates after the broker amends the slip. */
export function isApacStorageRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal allocates for the monthly bordereau. */
export function isApacStorageRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal screens once the treaty year rolls over. */
export function isApacStorageRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reverses for sanction screening. */
export function isApacStorageRenewalWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal re-rates so finance can reconcile. */
export function isApacStorageRenewalWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reports on after the broker amends the slip. */
export function isApacStorageRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal extracts for the monthly bordereau. */
export function isApacStorageRenewalWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reports on after the broker amends the slip. */
export function isApacStorageRenewalWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal re-rates for sanction screening. */
export function isApacStorageRenewalWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal screens once the treaty year rolls over. */
export function isApacStorageRenewalWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal reverses for the nightly close. */
export function isApacStorageRenewalWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal loads so finance can reconcile. */
export function isApacStorageRenewalWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

