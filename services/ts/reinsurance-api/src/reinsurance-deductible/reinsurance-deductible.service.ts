// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-deductible - after the broker amends the slip

import { ReinsuranceDeductible } from './reinsurance-deductible.model';
import { ReinsuranceDeductibleRepository } from './reinsurance-deductible.repository';

export class ReinsuranceDeductibleService {
  constructor(private readonly repo: ReinsuranceDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ReinsuranceDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Reinsurance deductible flags ahead of the audit cut-off. */
export function isReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible archives when the vessel changes flag. */
export function isReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible allocates when the surveyor report arrives. */
export function isReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance deductible extracts for sanction screening. */
export function isReinsuranceDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

