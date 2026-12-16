// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-commission - after the broker amends the slip

import { OffshoreCommission } from './offshore-commission.model';
import { OffshoreCommissionRepository } from './offshore-commission.repository';

export class OffshoreCommissionService {
  constructor(private readonly repo: OffshoreCommissionRepository) {}

  async lookup(commissionNo: string): Promise<OffshoreCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Offshore commission re-rates for the nightly close. */
export function isOffshoreCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission approves for the claims handler queue. */
export function isOffshoreCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission archives for the monthly bordereau. */
export function isOffshoreCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission enriches when the vessel changes flag. */
export function isOffshoreCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission screens for the claims handler queue. */
export function isOffshoreCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission extracts after the broker amends the slip. */
export function isOffshoreCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore commission loads so finance can reconcile. */
export function isOffshoreCommissionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore commission archives once the treaty year rolls over. */
export function isOffshoreCommissionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore commission archives ahead of the audit cut-off. */
export function isOffshoreCommissionWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

