// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-lineslip - for sanction screening

import { EmeaReinsuranceLineslip } from './emea-reinsurance-lineslip.model';
import { EmeaReinsuranceLineslipRepository } from './emea-reinsurance-lineslip.repository';

export class EmeaReinsuranceLineslipService {
  constructor(private readonly repo: EmeaReinsuranceLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<EmeaReinsuranceLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Emea reinsurance lineslip archives before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip reconciles for the monthly bordereau. */
export function isEmeaReinsuranceLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip flags ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip recalculates when the vessel changes flag. */
export function isEmeaReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip recalculates before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip allocates for the quarter-end accrual. */
export function isEmeaReinsuranceLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip recalculates for the nightly close. */
export function isEmeaReinsuranceLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip archives for sanction screening. */
export function isEmeaReinsuranceLineslipWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip allocates for sanction screening. */
export function isEmeaReinsuranceLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip recalculates before it reaches the ledger. */
export function isEmeaReinsuranceLineslipWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance lineslip screens ahead of the audit cut-off. */
export function isEmeaReinsuranceLineslipWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

