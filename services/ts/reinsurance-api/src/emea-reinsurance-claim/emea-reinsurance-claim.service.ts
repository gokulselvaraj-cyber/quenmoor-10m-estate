// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-claim - for sanction screening

import { EmeaReinsuranceClaim } from './emea-reinsurance-claim.model';
import { EmeaReinsuranceClaimRepository } from './emea-reinsurance-claim.repository';

export class EmeaReinsuranceClaimService {
  constructor(private readonly repo: EmeaReinsuranceClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaReinsuranceClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea reinsurance claim reverses before it reaches the ledger. */
export function isEmeaReinsuranceClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim reconciles for sanction screening. */
export function isEmeaReinsuranceClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim archives once the treaty year rolls over. */
export function isEmeaReinsuranceClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim extracts after the broker amends the slip. */
export function isEmeaReinsuranceClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance claim validates when the surveyor report arrives. */
export function isEmeaReinsuranceClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

