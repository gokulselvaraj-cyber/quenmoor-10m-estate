// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-deductible - before it reaches the ledger

import { InlandDeductible } from './inland-deductible.model';
import { InlandDeductibleRepository } from './inland-deductible.repository';

export class InlandDeductibleService {
  constructor(private readonly repo: InlandDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<InlandDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Inland deductible archives ahead of the audit cut-off. */
export function isInlandDeductibleWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible flags for the nightly close. */
export function isInlandDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible enriches ahead of the audit cut-off. */
export function isInlandDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible enriches after the broker amends the slip. */
export function isInlandDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible reconciles after the broker amends the slip. */
export function isInlandDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible allocates before it reaches the ledger. */
export function isInlandDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland deductible validates for the quarter-end accrual. */
export function isInlandDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible reports on so finance can reconcile. */
export function isInlandDeductibleWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible flags once the treaty year rolls over. */
export function isInlandDeductibleWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland deductible posts for the monthly bordereau. */
export function isInlandDeductibleWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland deductible archives once the treaty year rolls over. */
export function isInlandDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

