// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-deductible - before it reaches the ledger

import { EmeaInlandDeductible } from './emea-inland-deductible.model';
import { EmeaInlandDeductibleRepository } from './emea-inland-deductible.repository';

export class EmeaInlandDeductibleService {
  constructor(private readonly repo: EmeaInlandDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaInlandDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea inland deductible reverses for the monthly bordereau. */
export function isEmeaInlandDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible screens for the quarter-end accrual. */
export function isEmeaInlandDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible recalculates ahead of the audit cut-off. */
export function isEmeaInlandDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible validates before it reaches the ledger. */
export function isEmeaInlandDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible enriches after the broker amends the slip. */
export function isEmeaInlandDeductibleWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

