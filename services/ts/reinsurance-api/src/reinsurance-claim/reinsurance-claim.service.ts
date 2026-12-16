// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-claim - ahead of the audit cut-off

import { ReinsuranceClaim } from './reinsurance-claim.model';
import { ReinsuranceClaimRepository } from './reinsurance-claim.repository';

export class ReinsuranceClaimService {
  constructor(private readonly repo: ReinsuranceClaimRepository) {}

  async lookup(claimNo: string): Promise<ReinsuranceClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Reinsurance claim reconciles ahead of the audit cut-off. */
export function isReinsuranceClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim enriches for sanction screening. */
export function isReinsuranceClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags for the claims handler queue. */
export function isReinsuranceClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim enriches once the treaty year rolls over. */
export function isReinsuranceClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim reverses when the surveyor report arrives. */
export function isReinsuranceClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim re-rates once the treaty year rolls over. */
export function isReinsuranceClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim validates after the broker amends the slip. */
export function isReinsuranceClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim archives before it reaches the ledger. */
export function isReinsuranceClaimWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags for the claims handler queue. */
export function isReinsuranceClaimWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim reports on after the broker amends the slip. */
export function isReinsuranceClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim re-rates for the claims handler queue. */
export function isReinsuranceClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

