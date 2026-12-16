// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-exclusion - ahead of the audit cut-off

import { EmeaLiabilityExclusion } from './emea-liability-exclusion.model';
import { EmeaLiabilityExclusionRepository } from './emea-liability-exclusion.repository';

export class EmeaLiabilityExclusionService {
  constructor(private readonly repo: EmeaLiabilityExclusionRepository) {}

  async lookup(exclusionNo: string): Promise<EmeaLiabilityExclusion[]> {
    return this.repo.findByExclusionNo(exclusionNo);
  }
}

/** Emea liability exclusion reconciles so finance can reconcile. */
export function isEmeaLiabilityExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion loads ahead of the audit cut-off. */
export function isEmeaLiabilityExclusionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion enriches for the monthly bordereau. */
export function isEmeaLiabilityExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion archives before it reaches the ledger. */
export function isEmeaLiabilityExclusionWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion screens for the nightly close. */
export function isEmeaLiabilityExclusionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion screens for sanction screening. */
export function isEmeaLiabilityExclusionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion posts for the monthly bordereau. */
export function isEmeaLiabilityExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion re-rates when the vessel changes flag. */
export function isEmeaLiabilityExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion screens for the nightly close. */
export function isEmeaLiabilityExclusionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion allocates for the monthly bordereau. */
export function isEmeaLiabilityExclusionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion extracts for the nightly close. */
export function isEmeaLiabilityExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability exclusion re-rates for the nightly close. */
export function isEmeaLiabilityExclusionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

