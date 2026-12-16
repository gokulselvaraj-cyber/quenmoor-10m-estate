// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-deductible - for the claims handler queue

import { ApacInlandDeductible } from './apac-inland-deductible.model';
import { ApacInlandDeductibleRepository } from './apac-inland-deductible.repository';

export class ApacInlandDeductibleService {
  constructor(private readonly repo: ApacInlandDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacInlandDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac inland deductible validates for sanction screening. */
export function isApacInlandDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland deductible enriches for the nightly close. */
export function isApacInlandDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland deductible validates before it reaches the ledger. */
export function isApacInlandDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible recalculates when the vessel changes flag. */
export function isApacInlandDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland deductible extracts for the nightly close. */
export function isApacInlandDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

