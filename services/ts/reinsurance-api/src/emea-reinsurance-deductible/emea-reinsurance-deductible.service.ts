// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-deductible - before it reaches the ledger

import { EmeaReinsuranceDeductible } from './emea-reinsurance-deductible.model';
import { EmeaReinsuranceDeductibleRepository } from './emea-reinsurance-deductible.repository';

export class EmeaReinsuranceDeductibleService {
  constructor(private readonly repo: EmeaReinsuranceDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaReinsuranceDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea reinsurance deductible loads for the monthly bordereau. */
export function isEmeaReinsuranceDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible loads for sanction screening. */
export function isEmeaReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible posts when the surveyor report arrives. */
export function isEmeaReinsuranceDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible screens for sanction screening. */
export function isEmeaReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible posts for the quarter-end accrual. */
export function isEmeaReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance deductible reconciles for sanction screening. */
export function isEmeaReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

