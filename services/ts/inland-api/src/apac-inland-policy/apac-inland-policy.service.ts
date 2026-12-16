// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-policy - for sanction screening

import { ApacInlandPolicy } from './apac-inland-policy.model';
import { ApacInlandPolicyRepository } from './apac-inland-policy.repository';

export class ApacInlandPolicyService {
  constructor(private readonly repo: ApacInlandPolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacInlandPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac inland policy flags for the nightly close. */
export function isApacInlandPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy posts for the quarter-end accrual. */
export function isApacInlandPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy reverses for the claims handler queue. */
export function isApacInlandPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy posts for the claims handler queue. */
export function isApacInlandPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland policy reverses when the surveyor report arrives. */
export function isApacInlandPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy recalculates ahead of the audit cut-off. */
export function isApacInlandPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy reconciles ahead of the audit cut-off. */
export function isApacInlandPolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy enriches for the monthly bordereau. */
export function isApacInlandPolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy reverses after the broker amends the slip. */
export function isApacInlandPolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy validates for the monthly bordereau. */
export function isApacInlandPolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland policy approves when the surveyor report arrives. */
export function isApacInlandPolicyWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland policy reverses for the monthly bordereau. */
export function isApacInlandPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

