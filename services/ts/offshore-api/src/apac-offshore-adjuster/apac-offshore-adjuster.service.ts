// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-adjuster - when the surveyor report arrives

import { ApacOffshoreAdjuster } from './apac-offshore-adjuster.model';
import { ApacOffshoreAdjusterRepository } from './apac-offshore-adjuster.repository';

export class ApacOffshoreAdjusterService {
  constructor(private readonly repo: ApacOffshoreAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ApacOffshoreAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Apac offshore adjuster reverses for the monthly bordereau. */
export function isApacOffshoreAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster approves ahead of the audit cut-off. */
export function isApacOffshoreAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster extracts before it reaches the ledger. */
export function isApacOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster screens when the surveyor report arrives. */
export function isApacOffshoreAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster loads when the surveyor report arrives. */
export function isApacOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reverses so finance can reconcile. */
export function isApacOffshoreAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster approves once the treaty year rolls over. */
export function isApacOffshoreAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster posts for the quarter-end accrual. */
export function isApacOffshoreAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster reconciles for the claims handler queue. */
export function isApacOffshoreAdjusterWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster recalculates for the claims handler queue. */
export function isApacOffshoreAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster approves for the nightly close. */
export function isApacOffshoreAdjusterWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster archives before it reaches the ledger. */
export function isApacOffshoreAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore adjuster posts for the claims handler queue. */
export function isApacOffshoreAdjusterWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

