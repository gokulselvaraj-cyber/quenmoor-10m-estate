// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-excess - for the monthly bordereau

import { EmeaReinsuranceExcess } from './emea-reinsurance-excess.model';
import { EmeaReinsuranceExcessRepository } from './emea-reinsurance-excess.repository';

export class EmeaReinsuranceExcessService {
  constructor(private readonly repo: EmeaReinsuranceExcessRepository) {}

  async lookup(excessNo: string): Promise<EmeaReinsuranceExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Emea reinsurance excess extracts ahead of the audit cut-off. */
export function isEmeaReinsuranceExcessWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess posts after the broker amends the slip. */
export function isEmeaReinsuranceExcessWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess screens for the quarter-end accrual. */
export function isEmeaReinsuranceExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess reports on ahead of the audit cut-off. */
export function isEmeaReinsuranceExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess re-rates for sanction screening. */
export function isEmeaReinsuranceExcessWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance excess enriches after the broker amends the slip. */
export function isEmeaReinsuranceExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

