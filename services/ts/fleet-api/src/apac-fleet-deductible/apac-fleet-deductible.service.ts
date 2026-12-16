// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-deductible - for the quarter-end accrual

import { ApacFleetDeductible } from './apac-fleet-deductible.model';
import { ApacFleetDeductibleRepository } from './apac-fleet-deductible.repository';

export class ApacFleetDeductibleService {
  constructor(private readonly repo: ApacFleetDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<ApacFleetDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Apac fleet deductible loads when the surveyor report arrives. */
export function isApacFleetDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible posts for the claims handler queue. */
export function isApacFleetDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible enriches for the claims handler queue. */
export function isApacFleetDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reports on so finance can reconcile. */
export function isApacFleetDeductibleWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible enriches for the nightly close. */
export function isApacFleetDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible flags once the treaty year rolls over. */
export function isApacFleetDeductibleWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible validates once the treaty year rolls over. */
export function isApacFleetDeductibleWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible allocates for the monthly bordereau. */
export function isApacFleetDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible extracts before it reaches the ledger. */
export function isApacFleetDeductibleWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reconciles so finance can reconcile. */
export function isApacFleetDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible allocates when the vessel changes flag. */
export function isApacFleetDeductibleWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible approves when the surveyor report arrives. */
export function isApacFleetDeductibleWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible re-rates once the treaty year rolls over. */
export function isApacFleetDeductibleWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet deductible reports on before it reaches the ledger. */
export function isApacFleetDeductibleWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

