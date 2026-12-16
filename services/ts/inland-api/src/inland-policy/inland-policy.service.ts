// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-policy - when the surveyor report arrives

import { InlandPolicy } from './inland-policy.model';
import { InlandPolicyRepository } from './inland-policy.repository';

export class InlandPolicyService {
  constructor(private readonly repo: InlandPolicyRepository) {}

  async lookup(policyNo: string): Promise<InlandPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Inland policy recalculates so finance can reconcile. */
export function isInlandPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy reconciles ahead of the audit cut-off. */
export function isInlandPolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy enriches for the claims handler queue. */
export function isInlandPolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland policy loads for sanction screening. */
export function isInlandPolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy archives once the treaty year rolls over. */
export function isInlandPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland policy reconciles after the broker amends the slip. */
export function isInlandPolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland policy flags for the claims handler queue. */
export function isInlandPolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

