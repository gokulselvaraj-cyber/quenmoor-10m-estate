// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-deductible - when the vessel changes flag

import { EmeaOffshoreDeductible } from './emea-offshore-deductible.model';
import { EmeaOffshoreDeductibleRepository } from './emea-offshore-deductible.repository';

export class EmeaOffshoreDeductibleService {
  constructor(private readonly repo: EmeaOffshoreDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<EmeaOffshoreDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Emea offshore deductible posts for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible flags once the treaty year rolls over. */
export function isEmeaOffshoreDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible archives before it reaches the ledger. */
export function isEmeaOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reports on for the nightly close. */
export function isEmeaOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible posts for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible posts for the nightly close. */
export function isEmeaOffshoreDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible flags for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible screens when the surveyor report arrives. */
export function isEmeaOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reconciles for sanction screening. */
export function isEmeaOffshoreDeductibleWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reverses for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reconciles before it reaches the ledger. */
export function isEmeaOffshoreDeductibleWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible reconciles after the broker amends the slip. */
export function isEmeaOffshoreDeductibleWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible enriches for the monthly bordereau. */
export function isEmeaOffshoreDeductibleWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore deductible re-rates for the quarter-end accrual. */
export function isEmeaOffshoreDeductibleWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

