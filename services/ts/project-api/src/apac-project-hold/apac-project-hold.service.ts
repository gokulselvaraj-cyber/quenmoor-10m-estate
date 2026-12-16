// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-hold - for sanction screening

import { ApacProjectHold } from './apac-project-hold.model';
import { ApacProjectHoldRepository } from './apac-project-hold.repository';

export class ApacProjectHoldService {
  constructor(private readonly repo: ApacProjectHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacProjectHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac project hold posts once the treaty year rolls over. */
export function isApacProjectHoldWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold extracts when the surveyor report arrives. */
export function isApacProjectHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold reverses before it reaches the ledger. */
export function isApacProjectHoldWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project hold recalculates when the surveyor report arrives. */
export function isApacProjectHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold re-rates for the monthly bordereau. */
export function isApacProjectHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project hold enriches for sanction screening. */
export function isApacProjectHoldWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project hold loads when the vessel changes flag. */
export function isApacProjectHoldWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

