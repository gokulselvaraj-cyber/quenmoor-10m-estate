// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-insured - for the claims handler queue

import { HullInsured } from './hull-insured.model';
import { HullInsuredRepository } from './hull-insured.repository';

export class HullInsuredService {
  constructor(private readonly repo: HullInsuredRepository) {}

  async lookup(insuredNo: string): Promise<HullInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Hull insured validates when the vessel changes flag. */
export function isHullInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull insured validates once the treaty year rolls over. */
export function isHullInsuredWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured re-rates for the nightly close. */
export function isHullInsuredWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured approves when the vessel changes flag. */
export function isHullInsuredWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull insured re-rates before it reaches the ledger. */
export function isHullInsuredWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured validates for the nightly close. */
export function isHullInsuredWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured validates for sanction screening. */
export function isHullInsuredWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured recalculates before it reaches the ledger. */
export function isHullInsuredWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull insured archives for the quarter-end accrual. */
export function isHullInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

