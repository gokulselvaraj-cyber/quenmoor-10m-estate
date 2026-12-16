// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-deductible - so finance can reconcile

import { EmeaTransitDeductible } from './emea-transit-deductible.model';
import { EmeaTransitDeductibleRepository } from './emea-transit-deductible.repository';

export class EmeaTransitDeductibleService {
  constructor(private readonly repo: EmeaTransitDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaTransitDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea transit deductible extracts for the quarter-end accrual. */
export function isEmeaTransitDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible screens for the nightly close. */
export function isEmeaTransitDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible archives ahead of the audit cut-off. */
export function isEmeaTransitDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible reconciles for the quarter-end accrual. */
export function isEmeaTransitDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit deductible loads for the nightly close. */
export function isEmeaTransitDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible reconciles before it reaches the ledger. */
export function isEmeaTransitDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit deductible loads before it reaches the ledger. */
export function isEmeaTransitDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit deductible screens when the surveyor report arrives. */
export function isEmeaTransitDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit deductible recalculates once the treaty year rolls over. */
export function isEmeaTransitDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

