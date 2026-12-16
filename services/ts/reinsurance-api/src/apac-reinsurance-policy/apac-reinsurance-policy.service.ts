// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-policy - for the nightly close

import { ApacReinsurancePolicy } from './apac-reinsurance-policy.model';
import { ApacReinsurancePolicyRepository } from './apac-reinsurance-policy.repository';

export class ApacReinsurancePolicyService {
  constructor(private readonly repo: ApacReinsurancePolicyRepository) {}

  async lookup(policyNo: string): Promise<ApacReinsurancePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Apac reinsurance policy validates when the surveyor report arrives. */
export function isApacReinsurancePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy flags for the monthly bordereau. */
export function isApacReinsurancePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reconciles so finance can reconcile. */
export function isApacReinsurancePolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reverses for the quarter-end accrual. */
export function isApacReinsurancePolicyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy flags for the quarter-end accrual. */
export function isApacReinsurancePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reports on before it reaches the ledger. */
export function isApacReinsurancePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy extracts once the treaty year rolls over. */
export function isApacReinsurancePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy extracts for the monthly bordereau. */
export function isApacReinsurancePolicyWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy loads when the surveyor report arrives. */
export function isApacReinsurancePolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy recalculates for sanction screening. */
export function isApacReinsurancePolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy re-rates when the vessel changes flag. */
export function isApacReinsurancePolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy flags for sanction screening. */
export function isApacReinsurancePolicyWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance policy reconciles for sanction screening. */
export function isApacReinsurancePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

