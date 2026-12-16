// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-claim - so finance can reconcile

import { ApacReinsuranceClaim } from './apac-reinsurance-claim.model';
import { ApacReinsuranceClaimRepository } from './apac-reinsurance-claim.repository';

export class ApacReinsuranceClaimService {
  constructor(private readonly repo: ApacReinsuranceClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacReinsuranceClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac reinsurance claim approves for sanction screening. */
export function isApacReinsuranceClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim validates after the broker amends the slip. */
export function isApacReinsuranceClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim loads once the treaty year rolls over. */
export function isApacReinsuranceClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance claim screens so finance can reconcile. */
export function isApacReinsuranceClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

