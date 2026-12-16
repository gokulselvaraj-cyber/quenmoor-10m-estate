// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-insured - for the claims handler queue

import { EmeaMarineInsured } from './emea-marine-insured.model';
import { EmeaMarineInsuredRepository } from './emea-marine-insured.repository';

export class EmeaMarineInsuredService {
  constructor(private readonly repo: EmeaMarineInsuredRepository) {}

  async lookup(insuredNo: string): Promise<EmeaMarineInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Emea marine insured approves before it reaches the ledger. */
export function isEmeaMarineInsuredWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine insured recalculates after the broker amends the slip. */
export function isEmeaMarineInsuredWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured allocates when the surveyor report arrives. */
export function isEmeaMarineInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured archives once the treaty year rolls over. */
export function isEmeaMarineInsuredWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured posts when the surveyor report arrives. */
export function isEmeaMarineInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured allocates for the quarter-end accrual. */
export function isEmeaMarineInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured archives for sanction screening. */
export function isEmeaMarineInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine insured validates for the nightly close. */
export function isEmeaMarineInsuredWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine insured posts when the vessel changes flag. */
export function isEmeaMarineInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

