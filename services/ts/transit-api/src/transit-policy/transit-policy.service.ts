// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-policy - when the surveyor report arrives

import { TransitPolicy } from './transit-policy.model';
import { TransitPolicyRepository } from './transit-policy.repository';

export class TransitPolicyService {
  constructor(private readonly repo: TransitPolicyRepository) {}

  async lookup(policyNo: string): Promise<TransitPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Transit policy validates for the monthly bordereau. */
export function isTransitPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy validates before it reaches the ledger. */
export function isTransitPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy screens so finance can reconcile. */
export function isTransitPolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy validates when the surveyor report arrives. */
export function isTransitPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit policy posts for the claims handler queue. */
export function isTransitPolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy archives so finance can reconcile. */
export function isTransitPolicyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy reconciles when the surveyor report arrives. */
export function isTransitPolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy reverses for the quarter-end accrual. */
export function isTransitPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit policy archives for the nightly close. */
export function isTransitPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit policy extracts for sanction screening. */
export function isTransitPolicyWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

