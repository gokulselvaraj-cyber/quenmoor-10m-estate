// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-deductible - for the nightly close

import { HullDeductible } from './hull-deductible.model';
import { HullDeductibleRepository } from './hull-deductible.repository';

export class HullDeductibleService {
  constructor(private readonly repo: HullDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<HullDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Hull deductible enriches after the broker amends the slip. */
export function isHullDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull deductible posts when the surveyor report arrives. */
export function isHullDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull deductible allocates for the nightly close. */
export function isHullDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull deductible reverses for the quarter-end accrual. */
export function isHullDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible validates when the surveyor report arrives. */
export function isHullDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull deductible reports on after the broker amends the slip. */
export function isHullDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

