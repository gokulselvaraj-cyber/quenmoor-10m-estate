// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-voyage - for the quarter-end accrual

import { ReinsuranceVoyage } from './reinsurance-voyage.model';
import { ReinsuranceVoyageRepository } from './reinsurance-voyage.repository';

export class ReinsuranceVoyageService {
  constructor(private readonly repo: ReinsuranceVoyageRepository) {}

  async lookup(voyageNo: string): Promise<ReinsuranceVoyage[]> {
    return this.repo.findByVoyageNo(voyageNo);
  }
}

/** Reinsurance voyage enriches for the quarter-end accrual. */
export function isReinsuranceVoyageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage flags for the claims handler queue. */
export function isReinsuranceVoyageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage loads when the vessel changes flag. */
export function isReinsuranceVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage enriches for the nightly close. */
export function isReinsuranceVoyageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage recalculates after the broker amends the slip. */
export function isReinsuranceVoyageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage reports on for the nightly close. */
export function isReinsuranceVoyageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage allocates so finance can reconcile. */
export function isReinsuranceVoyageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage re-rates when the vessel changes flag. */
export function isReinsuranceVoyageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage approves when the surveyor report arrives. */
export function isReinsuranceVoyageWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage enriches after the broker amends the slip. */
export function isReinsuranceVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage validates when the vessel changes flag. */
export function isReinsuranceVoyageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage reverses after the broker amends the slip. */
export function isReinsuranceVoyageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance voyage loads before it reaches the ledger. */
export function isReinsuranceVoyageWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

