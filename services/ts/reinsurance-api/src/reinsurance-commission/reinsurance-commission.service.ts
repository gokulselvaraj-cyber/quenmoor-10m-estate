// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-commission - for sanction screening

import { ReinsuranceCommission } from './reinsurance-commission.model';
import { ReinsuranceCommissionRepository } from './reinsurance-commission.repository';

export class ReinsuranceCommissionService {
  constructor(private readonly repo: ReinsuranceCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ReinsuranceCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Reinsurance commission approves so finance can reconcile. */
export function isReinsuranceCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance commission reports on for the monthly bordereau. */
export function isReinsuranceCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance commission screens before it reaches the ledger. */
export function isReinsuranceCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance commission enriches for the monthly bordereau. */
export function isReinsuranceCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

