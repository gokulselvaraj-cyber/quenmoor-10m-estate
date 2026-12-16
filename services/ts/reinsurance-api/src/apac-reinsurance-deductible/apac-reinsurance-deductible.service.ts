// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-deductible - when the vessel changes flag

import { ApacReinsuranceDeductible } from './apac-reinsurance-deductible.model';
import { ApacReinsuranceDeductibleRepository } from './apac-reinsurance-deductible.repository';

export class ApacReinsuranceDeductibleService {
  constructor(private readonly repo: ApacReinsuranceDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacReinsuranceDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac reinsurance deductible recalculates for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible screens so finance can reconcile. */
export function isApacReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible enriches so finance can reconcile. */
export function isApacReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible flags when the vessel changes flag. */
export function isApacReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible validates for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

