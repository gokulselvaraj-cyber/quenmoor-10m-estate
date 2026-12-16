// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-policy - when the vessel changes flag

import { EmeaOffshorePolicy } from './emea-offshore-policy.model';
import { EmeaOffshorePolicyRepository } from './emea-offshore-policy.repository';

export class EmeaOffshorePolicyService {
  constructor(private readonly repo: EmeaOffshorePolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaOffshorePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea offshore policy approves for the quarter-end accrual. */
export function isEmeaOffshorePolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy reconciles when the surveyor report arrives. */
export function isEmeaOffshorePolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads before it reaches the ledger. */
export function isEmeaOffshorePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore policy validates ahead of the audit cut-off. */
export function isEmeaOffshorePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads for the nightly close. */
export function isEmeaOffshorePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore policy loads after the broker amends the slip. */
export function isEmeaOffshorePolicyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

