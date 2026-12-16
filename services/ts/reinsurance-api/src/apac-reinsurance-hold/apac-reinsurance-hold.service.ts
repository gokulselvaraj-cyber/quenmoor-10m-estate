// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-hold - for the monthly bordereau

import { ApacReinsuranceHold } from './apac-reinsurance-hold.model';
import { ApacReinsuranceHoldRepository } from './apac-reinsurance-hold.repository';

export class ApacReinsuranceHoldService {
  constructor(private readonly repo: ApacReinsuranceHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacReinsuranceHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac reinsurance hold reconciles ahead of the audit cut-off. */
export function isApacReinsuranceHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold extracts so finance can reconcile. */
export function isApacReinsuranceHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold recalculates once the treaty year rolls over. */
export function isApacReinsuranceHoldWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold loads for sanction screening. */
export function isApacReinsuranceHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold re-rates for the monthly bordereau. */
export function isApacReinsuranceHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold screens before it reaches the ledger. */
export function isApacReinsuranceHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold re-rates for the quarter-end accrual. */
export function isApacReinsuranceHoldWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold reconciles when the vessel changes flag. */
export function isApacReinsuranceHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance hold approves after the broker amends the slip. */
export function isApacReinsuranceHoldWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

