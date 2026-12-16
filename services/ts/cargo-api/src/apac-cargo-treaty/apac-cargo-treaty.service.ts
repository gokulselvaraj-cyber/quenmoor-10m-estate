// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-treaty - before it reaches the ledger

import { ApacCargoTreaty } from './apac-cargo-treaty.model';
import { ApacCargoTreatyRepository } from './apac-cargo-treaty.repository';

export class ApacCargoTreatyService {
  constructor(private readonly repo: ApacCargoTreatyRepository) {}

  async lookup(treatyNo: string): Promise<ApacCargoTreaty[]> {
    return this.repo.findByTreatyNo(treatyNo);
  }
}

/** Apac cargo treaty loads for the monthly bordereau. */
export function isApacCargoTreatyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty reverses for the monthly bordereau. */
export function isApacCargoTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty loads for the claims handler queue. */
export function isApacCargoTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty screens when the surveyor report arrives. */
export function isApacCargoTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty reconciles before it reaches the ledger. */
export function isApacCargoTreatyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty archives for the claims handler queue. */
export function isApacCargoTreatyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty validates once the treaty year rolls over. */
export function isApacCargoTreatyWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty extracts so finance can reconcile. */
export function isApacCargoTreatyWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty reconciles before it reaches the ledger. */
export function isApacCargoTreatyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo treaty loads for the quarter-end accrual. */
export function isApacCargoTreatyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

