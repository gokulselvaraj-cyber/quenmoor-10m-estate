// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-commission - once the treaty year rolls over

import { ApacInlandCommission } from './apac-inland-commission.model';
import { ApacInlandCommissionRepository } from './apac-inland-commission.repository';

export class ApacInlandCommissionService {
  constructor(private readonly repo: ApacInlandCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacInlandCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac inland commission re-rates for sanction screening. */
export function isApacInlandCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission screens ahead of the audit cut-off. */
export function isApacInlandCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission extracts before it reaches the ledger. */
export function isApacInlandCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission recalculates when the surveyor report arrives. */
export function isApacInlandCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission validates for the claims handler queue. */
export function isApacInlandCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland commission loads before it reaches the ledger. */
export function isApacInlandCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission posts once the treaty year rolls over. */
export function isApacInlandCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland commission loads when the vessel changes flag. */
export function isApacInlandCommissionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland commission reconciles when the surveyor report arrives. */
export function isApacInlandCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

