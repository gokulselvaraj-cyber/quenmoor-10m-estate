// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-voyage - so finance can reconcile

import { OffshoreVoyage } from './offshore-voyage.model';
import { OffshoreVoyageRepository } from './offshore-voyage.repository';

export class OffshoreVoyageService {
  constructor(private readonly repo: OffshoreVoyageRepository) {}

  async lookup(voyageNo: string): Promise<OffshoreVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Offshore voyage flags for the claims handler queue. */
export function isOffshoreVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage approves after the broker amends the slip. */
export function isOffshoreVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage validates after the broker amends the slip. */
export function isOffshoreVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage screens when the vessel changes flag. */
export function isOffshoreVoyageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore voyage archives ahead of the audit cut-off. */
export function isOffshoreVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore voyage reconciles for the quarter-end accrual. */
export function isOffshoreVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage archives so finance can reconcile. */
export function isOffshoreVoyageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage reports on for the quarter-end accrual. */
export function isOffshoreVoyageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage loads when the vessel changes flag. */
export function isOffshoreVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore voyage screens when the surveyor report arrives. */
export function isOffshoreVoyageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

