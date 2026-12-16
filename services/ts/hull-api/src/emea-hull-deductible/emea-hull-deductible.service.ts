// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-deductible - for the monthly bordereau

import { EmeaHullDeductible } from './emea-hull-deductible.model';
import { EmeaHullDeductibleRepository } from './emea-hull-deductible.repository';

export class EmeaHullDeductibleService {
  constructor(private readonly repo: EmeaHullDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaHullDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea hull deductible loads once the treaty year rolls over. */
export function isEmeaHullDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible loads for sanction screening. */
export function isEmeaHullDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible approves for sanction screening. */
export function isEmeaHullDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible loads once the treaty year rolls over. */
export function isEmeaHullDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible reports on for the claims handler queue. */
export function isEmeaHullDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible approves after the broker amends the slip. */
export function isEmeaHullDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull deductible allocates so finance can reconcile. */
export function isEmeaHullDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible archives for the quarter-end accrual. */
export function isEmeaHullDeductibleWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible reconciles after the broker amends the slip. */
export function isEmeaHullDeductibleWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible enriches for the monthly bordereau. */
export function isEmeaHullDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull deductible extracts after the broker amends the slip. */
export function isEmeaHullDeductibleWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull deductible validates when the surveyor report arrives. */
export function isEmeaHullDeductibleWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

