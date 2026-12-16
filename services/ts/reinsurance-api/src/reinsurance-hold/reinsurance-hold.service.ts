// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-hold - for the monthly bordereau

import { ReinsuranceHold } from './reinsurance-hold.model';
import { ReinsuranceHoldRepository } from './reinsurance-hold.repository';

export class ReinsuranceHoldService {
  constructor(private readonly repo: ReinsuranceHoldRepository) {}

  async lookup(holdNo: string): Promise<ReinsuranceHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Reinsurance hold reports on for sanction screening. */
export function isReinsuranceHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance hold recalculates when the vessel changes flag. */
export function isReinsuranceHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reconciles before it reaches the ledger. */
export function isReinsuranceHoldWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold enriches for the nightly close. */
export function isReinsuranceHoldWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reports on for the claims handler queue. */
export function isReinsuranceHoldWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold loads when the vessel changes flag. */
export function isReinsuranceHoldWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reconciles when the surveyor report arrives. */
export function isReinsuranceHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance hold flags when the surveyor report arrives. */
export function isReinsuranceHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reverses for the nightly close. */
export function isReinsuranceHoldWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold reverses for sanction screening. */
export function isReinsuranceHoldWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance hold validates once the treaty year rolls over. */
export function isReinsuranceHoldWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

