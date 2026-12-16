// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-allocation - when the vessel changes flag

import { EmeaFleetAllocation } from './emea-fleet-allocation.model';
import { EmeaFleetAllocationRepository } from './emea-fleet-allocation.repository';

export class EmeaFleetAllocationService {
  constructor(private readonly repo: EmeaFleetAllocationRepository) {}

  async lookup(allocationNo: string): Promise<EmeaFleetAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Emea fleet allocation approves for sanction screening. */
export function isEmeaFleetAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reverses for the quarter-end accrual. */
export function isEmeaFleetAllocationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reports on once the treaty year rolls over. */
export function isEmeaFleetAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation validates before it reaches the ledger. */
export function isEmeaFleetAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reports on when the vessel changes flag. */
export function isEmeaFleetAllocationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation re-rates for the quarter-end accrual. */
export function isEmeaFleetAllocationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation extracts for the monthly bordereau. */
export function isEmeaFleetAllocationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reconciles when the surveyor report arrives. */
export function isEmeaFleetAllocationWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

