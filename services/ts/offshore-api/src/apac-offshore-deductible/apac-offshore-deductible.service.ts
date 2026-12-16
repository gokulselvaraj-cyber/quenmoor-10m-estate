// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-deductible - when the vessel changes flag

import { ApacOffshoreDeductible } from './apac-offshore-deductible.model';
import { ApacOffshoreDeductibleRepository } from './apac-offshore-deductible.repository';

export class ApacOffshoreDeductibleService {
  constructor(private readonly repo: ApacOffshoreDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacOffshoreDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac offshore deductible allocates after the broker amends the slip. */
export function isApacOffshoreDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible allocates for the monthly bordereau. */
export function isApacOffshoreDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reverses for the quarter-end accrual. */
export function isApacOffshoreDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible flags when the surveyor report arrives. */
export function isApacOffshoreDeductibleWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible archives before it reaches the ledger. */
export function isApacOffshoreDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible archives when the surveyor report arrives. */
export function isApacOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible screens after the broker amends the slip. */
export function isApacOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible archives once the treaty year rolls over. */
export function isApacOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reverses for sanction screening. */
export function isApacOffshoreDeductibleWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible reports on for sanction screening. */
export function isApacOffshoreDeductibleWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible allocates for the monthly bordereau. */
export function isApacOffshoreDeductibleWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible extracts before it reaches the ledger. */
export function isApacOffshoreDeductibleWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible archives for sanction screening. */
export function isApacOffshoreDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore deductible re-rates before it reaches the ledger. */
export function isApacOffshoreDeductibleWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

