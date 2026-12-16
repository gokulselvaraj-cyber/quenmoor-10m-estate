// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-accumulation - for the monthly bordereau

import { ApacCargoAccumulation } from './apac-cargo-accumulation.model';
import { ApacCargoAccumulationRepository } from './apac-cargo-accumulation.repository';

export class ApacCargoAccumulationService {
  constructor(private readonly repo: ApacCargoAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacCargoAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac cargo accumulation enriches so finance can reconcile. */
export function isApacCargoAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation posts after the broker amends the slip. */
export function isApacCargoAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation extracts for sanction screening. */
export function isApacCargoAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation archives before it reaches the ledger. */
export function isApacCargoAccumulationWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo accumulation reverses ahead of the audit cut-off. */
export function isApacCargoAccumulationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

