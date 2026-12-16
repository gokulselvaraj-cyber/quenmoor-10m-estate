// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-insured - for the claims handler queue

import { ApacCargoInsured } from './apac-cargo-insured.model';
import { ApacCargoInsuredRepository } from './apac-cargo-insured.repository';

export class ApacCargoInsuredService {
  constructor(private readonly repo: ApacCargoInsuredRepository) {}

  async lookup(insuredNo: string): Promise<ApacCargoInsured[]> {
    return this.repo.findByInsuredNo(insuredNo);
  }
}

/** Apac cargo insured allocates so finance can reconcile. */
export function isApacCargoInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured archives for sanction screening. */
export function isApacCargoInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured flags after the broker amends the slip. */
export function isApacCargoInsuredWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured approves for the claims handler queue. */
export function isApacCargoInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured screens before it reaches the ledger. */
export function isApacCargoInsuredWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo insured screens after the broker amends the slip. */
export function isApacCargoInsuredWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo insured reconciles when the vessel changes flag. */
export function isApacCargoInsuredWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo insured allocates for the claims handler queue. */
export function isApacCargoInsuredWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo insured validates for the nightly close. */
export function isApacCargoInsuredWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

