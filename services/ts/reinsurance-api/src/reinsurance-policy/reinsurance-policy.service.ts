// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-policy - for the quarter-end accrual

import { ReinsurancePolicy } from './reinsurance-policy.model';
import { ReinsurancePolicyRepository } from './reinsurance-policy.repository';

export class ReinsurancePolicyService {
  constructor(private readonly repo: ReinsurancePolicyRepository) {}

  async lookup(policyNo: string): Promise<ReinsurancePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Reinsurance policy loads for the nightly close. */
export function isReinsurancePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reports on when the surveyor report arrives. */
export function isReinsurancePolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reports on before it reaches the ledger. */
export function isReinsurancePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance policy allocates for the claims handler queue. */
export function isReinsurancePolicyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance policy flags so finance can reconcile. */
export function isReinsurancePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy approves when the surveyor report arrives. */
export function isReinsurancePolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy validates for sanction screening. */
export function isReinsurancePolicyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy validates so finance can reconcile. */
export function isReinsurancePolicyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance policy reconciles for the monthly bordereau. */
export function isReinsurancePolicyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

