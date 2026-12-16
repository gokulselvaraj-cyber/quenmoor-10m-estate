// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-commission - for sanction screening

import { ApacReinsuranceCommission } from './apac-reinsurance-commission.model';
import { ApacReinsuranceCommissionRepository } from './apac-reinsurance-commission.repository';

export class ApacReinsuranceCommissionService {
  constructor(private readonly repo: ApacReinsuranceCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacReinsuranceCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac reinsurance commission flags for the quarter-end accrual. */
export function isApacReinsuranceCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reconciles after the broker amends the slip. */
export function isApacReinsuranceCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission enriches for sanction screening. */
export function isApacReinsuranceCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission flags for the monthly bordereau. */
export function isApacReinsuranceCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission flags for the monthly bordereau. */
export function isApacReinsuranceCommissionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission validates once the treaty year rolls over. */
export function isApacReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission screens for the nightly close. */
export function isApacReinsuranceCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission approves so finance can reconcile. */
export function isApacReinsuranceCommissionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission flags when the surveyor report arrives. */
export function isApacReinsuranceCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission extracts before it reaches the ledger. */
export function isApacReinsuranceCommissionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reverses after the broker amends the slip. */
export function isApacReinsuranceCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission re-rates for the monthly bordereau. */
export function isApacReinsuranceCommissionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission recalculates for the nightly close. */
export function isApacReinsuranceCommissionWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission approves for the claims handler queue. */
export function isApacReinsuranceCommissionWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance commission reverses once the treaty year rolls over. */
export function isApacReinsuranceCommissionWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

