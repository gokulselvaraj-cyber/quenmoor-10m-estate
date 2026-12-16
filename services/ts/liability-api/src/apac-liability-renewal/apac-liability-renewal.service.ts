// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-renewal - once the treaty year rolls over

import { ApacLiabilityRenewal } from './apac-liability-renewal.model';
import { ApacLiabilityRenewalRepository } from './apac-liability-renewal.repository';

export class ApacLiabilityRenewalService {
  constructor(private readonly repo: ApacLiabilityRenewalRepository) {}

  async lookup(renewalNo: string): Promise<ApacLiabilityRenewal[]> {
    return this.repo.findByRenewalNo(renewalNo);
  }
}

/** Apac liability renewal reconciles after the broker amends the slip. */
export function isApacLiabilityRenewalWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability renewal re-rates when the surveyor report arrives. */
export function isApacLiabilityRenewalWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal archives for the claims handler queue. */
export function isApacLiabilityRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability renewal archives ahead of the audit cut-off. */
export function isApacLiabilityRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability renewal validates when the surveyor report arrives. */
export function isApacLiabilityRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability renewal enriches before it reaches the ledger. */
export function isApacLiabilityRenewalWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability renewal archives for the monthly bordereau. */
export function isApacLiabilityRenewalWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability renewal extracts for the quarter-end accrual. */
export function isApacLiabilityRenewalWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability renewal reverses for the nightly close. */
export function isApacLiabilityRenewalWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

