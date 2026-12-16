// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-salvage - for the quarter-end accrual

import { EmeaInlandSalvage } from './emea-inland-salvage.model';
import { EmeaInlandSalvageRepository } from './emea-inland-salvage.repository';

export class EmeaInlandSalvageService {
  constructor(private readonly repo: EmeaInlandSalvageRepository) {}

  async lookup(salvageNo: string): Promise<EmeaInlandSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Emea inland salvage loads for the quarter-end accrual. */
export function isEmeaInlandSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage re-rates for the nightly close. */
export function isEmeaInlandSalvageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage validates for the claims handler queue. */
export function isEmeaInlandSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reverses for the claims handler queue. */
export function isEmeaInlandSalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland salvage recalculates so finance can reconcile. */
export function isEmeaInlandSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage screens for the quarter-end accrual. */
export function isEmeaInlandSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage reports on when the vessel changes flag. */
export function isEmeaInlandSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland salvage flags after the broker amends the slip. */
export function isEmeaInlandSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

