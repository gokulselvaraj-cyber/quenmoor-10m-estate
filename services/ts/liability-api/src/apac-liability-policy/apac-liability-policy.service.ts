// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-policy - once the treaty year rolls over

import { ApacLiabilityPolicy } from './apac-liability-policy.model';
import { ApacLiabilityPolicyRepository } from './apac-liability-policy.repository';

export class ApacLiabilityPolicyService {
  constructor(private readonly repo: ApacLiabilityPolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacLiabilityPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac liability policy reports on for the monthly bordereau. */
export function isApacLiabilityPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy approves once the treaty year rolls over. */
export function isApacLiabilityPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy loads for the claims handler queue. */
export function isApacLiabilityPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability policy flags so finance can reconcile. */
export function isApacLiabilityPolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability policy approves so finance can reconcile. */
export function isApacLiabilityPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy enriches for the quarter-end accrual. */
export function isApacLiabilityPolicyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy extracts once the treaty year rolls over. */
export function isApacLiabilityPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability policy recalculates for the claims handler queue. */
export function isApacLiabilityPolicyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

