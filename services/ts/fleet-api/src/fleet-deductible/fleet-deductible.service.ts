// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-deductible - for the claims handler queue

import { FleetDeductible } from './fleet-deductible.model';
import { FleetDeductibleRepository } from './fleet-deductible.repository';

export class FleetDeductibleService {
  constructor(private readonly repo: FleetDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<FleetDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Fleet deductible posts after the broker amends the slip. */
export function isFleetDeductibleWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible re-rates so finance can reconcile. */
export function isFleetDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible reports on ahead of the audit cut-off. */
export function isFleetDeductibleWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible flags once the treaty year rolls over. */
export function isFleetDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible posts once the treaty year rolls over. */
export function isFleetDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible loads once the treaty year rolls over. */
export function isFleetDeductibleWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet deductible reports on for the claims handler queue. */
export function isFleetDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reconciles for the monthly bordereau. */
export function isFleetDeductibleWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible reports on for the nightly close. */
export function isFleetDeductibleWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet deductible allocates after the broker amends the slip. */
export function isFleetDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet deductible loads after the broker amends the slip. */
export function isFleetDeductibleWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

