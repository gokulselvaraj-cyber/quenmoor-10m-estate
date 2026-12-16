// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-hold - for the monthly bordereau

import { EmeaProjectHold } from './emea-project-hold.model';
import { EmeaProjectHoldRepository } from './emea-project-hold.repository';

export class EmeaProjectHoldService {
  constructor(private readonly repo: EmeaProjectHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaProjectHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea project hold reconciles for sanction screening. */
export function isEmeaProjectHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold loads when the vessel changes flag. */
export function isEmeaProjectHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project hold screens when the surveyor report arrives. */
export function isEmeaProjectHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold enriches for the quarter-end accrual. */
export function isEmeaProjectHoldWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold reconciles for the monthly bordereau. */
export function isEmeaProjectHoldWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project hold validates once the treaty year rolls over. */
export function isEmeaProjectHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project hold flags for the quarter-end accrual. */
export function isEmeaProjectHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

