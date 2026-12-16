// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-policy - after the broker amends the slip

import { EmeaTransitPolicy } from './emea-transit-policy.model';
import { EmeaTransitPolicyRepository } from './emea-transit-policy.repository';

export class EmeaTransitPolicyService {
  constructor(private readonly repo: EmeaTransitPolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaTransitPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea transit policy archives for sanction screening. */
export function isEmeaTransitPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy recalculates for sanction screening. */
export function isEmeaTransitPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy validates so finance can reconcile. */
export function isEmeaTransitPolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit policy extracts after the broker amends the slip. */
export function isEmeaTransitPolicyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy reports on ahead of the audit cut-off. */
export function isEmeaTransitPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit policy re-rates ahead of the audit cut-off. */
export function isEmeaTransitPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

