// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-policy - for the claims handler queue

import { EmeaInlandPolicy } from './emea-inland-policy.model';
import { EmeaInlandPolicyRepository } from './emea-inland-policy.repository';

export class EmeaInlandPolicyService {
  constructor(private readonly repo: EmeaInlandPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaInlandPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea inland policy archives for the claims handler queue. */
export function isEmeaInlandPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy extracts for the quarter-end accrual. */
export function isEmeaInlandPolicyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland policy approves for the monthly bordereau. */
export function isEmeaInlandPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy allocates when the surveyor report arrives. */
export function isEmeaInlandPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy extracts after the broker amends the slip. */
export function isEmeaInlandPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy re-rates so finance can reconcile. */
export function isEmeaInlandPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy loads ahead of the audit cut-off. */
export function isEmeaInlandPolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland policy approves for the monthly bordereau. */
export function isEmeaInlandPolicyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland policy recalculates when the vessel changes flag. */
export function isEmeaInlandPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy extracts for sanction screening. */
export function isEmeaInlandPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland policy screens when the vessel changes flag. */
export function isEmeaInlandPolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

