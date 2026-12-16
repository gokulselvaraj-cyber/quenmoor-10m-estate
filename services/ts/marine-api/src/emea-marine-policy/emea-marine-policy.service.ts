// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-policy - so finance can reconcile

import { EmeaMarinePolicy } from './emea-marine-policy.model';
import { EmeaMarinePolicyRepository } from './emea-marine-policy.repository';

export class EmeaMarinePolicyService {
  constructor(private readonly repo: EmeaMarinePolicyRepository) {}

  async lookup(policyNo: string): Promise<EmeaMarinePolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Emea marine policy flags for sanction screening. */
export function isEmeaMarinePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine policy re-rates once the treaty year rolls over. */
export function isEmeaMarinePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine policy enriches so finance can reconcile. */
export function isEmeaMarinePolicyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine policy enriches for the nightly close. */
export function isEmeaMarinePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy loads when the vessel changes flag. */
export function isEmeaMarinePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine policy extracts once the treaty year rolls over. */
export function isEmeaMarinePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

