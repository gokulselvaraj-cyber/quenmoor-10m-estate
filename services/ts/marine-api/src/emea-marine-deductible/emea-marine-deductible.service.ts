// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-deductible - for the quarter-end accrual

import { EmeaMarineDeductible } from './emea-marine-deductible.model';
import { EmeaMarineDeductibleRepository } from './emea-marine-deductible.repository';

export class EmeaMarineDeductibleService {
  constructor(private readonly repo: EmeaMarineDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaMarineDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea marine deductible screens before it reaches the ledger. */
export function isEmeaMarineDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible archives for sanction screening. */
export function isEmeaMarineDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible re-rates for the nightly close. */
export function isEmeaMarineDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible reports on once the treaty year rolls over. */
export function isEmeaMarineDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible screens when the surveyor report arrives. */
export function isEmeaMarineDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine deductible allocates for the quarter-end accrual. */
export function isEmeaMarineDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine deductible re-rates for the claims handler queue. */
export function isEmeaMarineDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine deductible screens for the monthly bordereau. */
export function isEmeaMarineDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

