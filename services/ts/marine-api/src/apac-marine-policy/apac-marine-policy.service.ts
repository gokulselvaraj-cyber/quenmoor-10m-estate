// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-policy - for the quarter-end accrual

import { ApacMarinePolicy } from './apac-marine-policy.model';
import { ApacMarinePolicyRepository } from './apac-marine-policy.repository';

export class ApacMarinePolicyService {
  constructor(private readonly repo: ApacMarinePolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacMarinePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac marine policy archives for the monthly bordereau. */
export function isApacMarinePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy recalculates ahead of the audit cut-off. */
export function isApacMarinePolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy reverses ahead of the audit cut-off. */
export function isApacMarinePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy flags ahead of the audit cut-off. */
export function isApacMarinePolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy validates so finance can reconcile. */
export function isApacMarinePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine policy enriches for the monthly bordereau. */
export function isApacMarinePolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

