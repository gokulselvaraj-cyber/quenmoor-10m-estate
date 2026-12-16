// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-policy - when the vessel changes flag

import { EmeaReinsurancePolicy } from './emea-reinsurance-policy.model';
import { EmeaReinsurancePolicyRepository } from './emea-reinsurance-policy.repository';

export class EmeaReinsurancePolicyService {
  constructor(private readonly repo: EmeaReinsurancePolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaReinsurancePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea reinsurance policy reconciles before it reaches the ledger. */
export function isEmeaReinsurancePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy recalculates for the claims handler queue. */
export function isEmeaReinsurancePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy recalculates for the nightly close. */
export function isEmeaReinsurancePolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reports on for the nightly close. */
export function isEmeaReinsurancePolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy allocates when the surveyor report arrives. */
export function isEmeaReinsurancePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy loads for the claims handler queue. */
export function isEmeaReinsurancePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy reconciles for the claims handler queue. */
export function isEmeaReinsurancePolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance policy archives for the monthly bordereau. */
export function isEmeaReinsurancePolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

