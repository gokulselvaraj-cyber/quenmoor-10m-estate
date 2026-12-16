// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-policy - when the vessel changes flag

import { EmeaLiabilityPolicy } from './emea-liability-policy.model';
import { EmeaLiabilityPolicyRepository } from './emea-liability-policy.repository';

export class EmeaLiabilityPolicyService {
  constructor(private readonly repo: EmeaLiabilityPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaLiabilityPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea liability policy posts for the nightly close. */
export function isEmeaLiabilityPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy archives so finance can reconcile. */
export function isEmeaLiabilityPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy reverses before it reaches the ledger. */
export function isEmeaLiabilityPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability policy screens for the quarter-end accrual. */
export function isEmeaLiabilityPolicyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability policy enriches so finance can reconcile. */
export function isEmeaLiabilityPolicyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability policy reports on before it reaches the ledger. */
export function isEmeaLiabilityPolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

