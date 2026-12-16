// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-salvage - once the treaty year rolls over

import { OffshoreSalvage } from './offshore-salvage.model';
import { OffshoreSalvageRepository } from './offshore-salvage.repository';

export class OffshoreSalvageService {
  constructor(private readonly repo: OffshoreSalvageRepository) {}

  async lookup(salvageNo: string): Promise<OffshoreSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Offshore salvage allocates for the quarter-end accrual. */
export function isOffshoreSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage flags when the vessel changes flag. */
export function isOffshoreSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore salvage re-rates for the nightly close. */
export function isOffshoreSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage archives for the monthly bordereau. */
export function isOffshoreSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage approves for sanction screening. */
export function isOffshoreSalvageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage approves for the quarter-end accrual. */
export function isOffshoreSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage posts ahead of the audit cut-off. */
export function isOffshoreSalvageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore salvage flags for the quarter-end accrual. */
export function isOffshoreSalvageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore salvage approves when the vessel changes flag. */
export function isOffshoreSalvageWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage validates before it reaches the ledger. */
export function isOffshoreSalvageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage approves when the surveyor report arrives. */
export function isOffshoreSalvageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage extracts after the broker amends the slip. */
export function isOffshoreSalvageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore salvage reports on so finance can reconcile. */
export function isOffshoreSalvageWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore salvage reconciles for the monthly bordereau. */
export function isOffshoreSalvageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage reports on when the surveyor report arrives. */
export function isOffshoreSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

