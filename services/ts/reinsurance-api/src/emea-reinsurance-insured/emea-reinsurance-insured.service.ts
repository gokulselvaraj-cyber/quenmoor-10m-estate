// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-insured - when the vessel changes flag

import { EmeaReinsuranceInsured } from './emea-reinsurance-insured.model';
import { EmeaReinsuranceInsuredRepository } from './emea-reinsurance-insured.repository';

export class EmeaReinsuranceInsuredService {
  constructor(private readonly repo: EmeaReinsuranceInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaReinsuranceInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea reinsurance insured validates for the nightly close. */
export function isEmeaReinsuranceInsuredWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured screens after the broker amends the slip. */
export function isEmeaReinsuranceInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured loads when the vessel changes flag. */
export function isEmeaReinsuranceInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured re-rates for sanction screening. */
export function isEmeaReinsuranceInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured reverses when the vessel changes flag. */
export function isEmeaReinsuranceInsuredWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance insured posts for sanction screening. */
export function isEmeaReinsuranceInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

