// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-policy - for the nightly close

import { ApacHullPolicy } from './apac-hull-policy.model';
import { ApacHullPolicyRepository } from './apac-hull-policy.repository';

export class ApacHullPolicyService {
  constructor(private readonly repo: ApacHullPolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacHullPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac hull policy screens ahead of the audit cut-off. */
export function isApacHullPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy extracts for the quarter-end accrual. */
export function isApacHullPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy flags when the surveyor report arrives. */
export function isApacHullPolicyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy reconciles before it reaches the ledger. */
export function isApacHullPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy screens for the monthly bordereau. */
export function isApacHullPolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy approves so finance can reconcile. */
export function isApacHullPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy archives for the nightly close. */
export function isApacHullPolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy allocates so finance can reconcile. */
export function isApacHullPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull policy recalculates so finance can reconcile. */
export function isApacHullPolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy posts after the broker amends the slip. */
export function isApacHullPolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull policy reconciles when the surveyor report arrives. */
export function isApacHullPolicyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull policy enriches once the treaty year rolls over. */
export function isApacHullPolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

