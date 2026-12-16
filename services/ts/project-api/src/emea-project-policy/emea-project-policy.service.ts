// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-policy - for the nightly close

import { EmeaProjectPolicy } from './emea-project-policy.model';
import { EmeaProjectPolicyRepository } from './emea-project-policy.repository';

export class EmeaProjectPolicyService {
  constructor(private readonly repo: EmeaProjectPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaProjectPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea project policy reconciles when the vessel changes flag. */
export function isEmeaProjectPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy loads for the nightly close. */
export function isEmeaProjectPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy extracts after the broker amends the slip. */
export function isEmeaProjectPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project policy enriches for the quarter-end accrual. */
export function isEmeaProjectPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy flags once the treaty year rolls over. */
export function isEmeaProjectPolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project policy loads when the vessel changes flag. */
export function isEmeaProjectPolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project policy reports on when the vessel changes flag. */
export function isEmeaProjectPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

