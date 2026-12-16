// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-adjuster - for the quarter-end accrual

import { EmeaStorageAdjuster } from './emea-storage-adjuster.model';
import { EmeaStorageAdjusterRepository } from './emea-storage-adjuster.repository';

export class EmeaStorageAdjusterService {
  constructor(private readonly repo: EmeaStorageAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<EmeaStorageAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Emea storage adjuster screens for sanction screening. */
export function isEmeaStorageAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster flags for the monthly bordereau. */
export function isEmeaStorageAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster reverses when the vessel changes flag. */
export function isEmeaStorageAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster enriches for the claims handler queue. */
export function isEmeaStorageAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster flags for the quarter-end accrual. */
export function isEmeaStorageAdjusterWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster allocates when the surveyor report arrives. */
export function isEmeaStorageAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster archives before it reaches the ledger. */
export function isEmeaStorageAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster screens for the nightly close. */
export function isEmeaStorageAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster loads for sanction screening. */
export function isEmeaStorageAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage adjuster allocates for the quarter-end accrual. */
export function isEmeaStorageAdjusterWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

