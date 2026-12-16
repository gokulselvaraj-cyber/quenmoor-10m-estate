// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-deductible - so finance can reconcile

import { ApacHullDeductible } from './apac-hull-deductible.model';
import { ApacHullDeductibleRepository } from './apac-hull-deductible.repository';

export class ApacHullDeductibleService {
  constructor(private readonly repo: ApacHullDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacHullDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac hull deductible reconciles when the vessel changes flag. */
export function isApacHullDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible posts for the claims handler queue. */
export function isApacHullDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible approves when the surveyor report arrives. */
export function isApacHullDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible flags for sanction screening. */
export function isApacHullDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible validates for the claims handler queue. */
export function isApacHullDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible reports on before it reaches the ledger. */
export function isApacHullDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible re-rates for the quarter-end accrual. */
export function isApacHullDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible re-rates for the monthly bordereau. */
export function isApacHullDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible loads when the vessel changes flag. */
export function isApacHullDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull deductible screens so finance can reconcile. */
export function isApacHullDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull deductible screens after the broker amends the slip. */
export function isApacHullDeductibleWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull deductible posts after the broker amends the slip. */
export function isApacHullDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

