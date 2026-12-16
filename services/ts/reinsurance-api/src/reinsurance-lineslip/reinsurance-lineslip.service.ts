// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-lineslip - for the claims handler queue

import { ReinsuranceLineslip } from './reinsurance-lineslip.model';
import { ReinsuranceLineslipRepository } from './reinsurance-lineslip.repository';

export class ReinsuranceLineslipService {
  constructor(private readonly repo: ReinsuranceLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ReinsuranceLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Reinsurance lineslip approves for the monthly bordereau. */
export function isReinsuranceLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip validates before it reaches the ledger. */
export function isReinsuranceLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip archives when the vessel changes flag. */
export function isReinsuranceLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip re-rates ahead of the audit cut-off. */
export function isReinsuranceLineslipWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip archives for the monthly bordereau. */
export function isReinsuranceLineslipWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip screens for the claims handler queue. */
export function isReinsuranceLineslipWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip loads for sanction screening. */
export function isReinsuranceLineslipWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip allocates for the quarter-end accrual. */
export function isReinsuranceLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip screens ahead of the audit cut-off. */
export function isReinsuranceLineslipWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance lineslip archives for sanction screening. */
export function isReinsuranceLineslipWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

