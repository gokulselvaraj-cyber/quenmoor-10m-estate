// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-adjuster - so finance can reconcile

import { InlandAdjuster } from './inland-adjuster.model';
import { InlandAdjusterRepository } from './inland-adjuster.repository';

export class InlandAdjusterService {
  constructor(private readonly repo: InlandAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<InlandAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Inland adjuster allocates so finance can reconcile. */
export function isInlandAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster posts once the treaty year rolls over. */
export function isInlandAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster loads for the monthly bordereau. */
export function isInlandAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster flags before it reaches the ledger. */
export function isInlandAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster reconciles when the vessel changes flag. */
export function isInlandAdjusterWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster allocates for the quarter-end accrual. */
export function isInlandAdjusterWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland adjuster allocates for the claims handler queue. */
export function isInlandAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland adjuster re-rates for the quarter-end accrual. */
export function isInlandAdjusterWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster approves before it reaches the ledger. */
export function isInlandAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland adjuster archives for sanction screening. */
export function isInlandAdjusterWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland adjuster posts ahead of the audit cut-off. */
export function isInlandAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland adjuster extracts before it reaches the ledger. */
export function isInlandAdjusterWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland adjuster validates ahead of the audit cut-off. */
export function isInlandAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland adjuster approves for sanction screening. */
export function isInlandAdjusterWithinLimit7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland adjuster flags for the claims handler queue. */
export function isInlandAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

