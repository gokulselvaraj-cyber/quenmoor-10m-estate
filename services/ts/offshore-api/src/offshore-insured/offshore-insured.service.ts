// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-insured - once the treaty year rolls over

import { OffshoreInsured } from './offshore-insured.model';
import { OffshoreInsuredRepository } from './offshore-insured.repository';

export class OffshoreInsuredService {
  constructor(private readonly repo: OffshoreInsuredRepository) {}

  async lookup(insuredNo: string): Promise<OffshoreInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Offshore insured recalculates so finance can reconcile. */
export function isOffshoreInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured extracts for sanction screening. */
export function isOffshoreInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured reports on when the surveyor report arrives. */
export function isOffshoreInsuredWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured extracts for the claims handler queue. */
export function isOffshoreInsuredWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured recalculates for the claims handler queue. */
export function isOffshoreInsuredWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured flags for the claims handler queue. */
export function isOffshoreInsuredWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore insured reverses once the treaty year rolls over. */
export function isOffshoreInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore insured flags after the broker amends the slip. */
export function isOffshoreInsuredWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore insured approves ahead of the audit cut-off. */
export function isOffshoreInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

