// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-salvage - when the surveyor report arrives

import { ApacCargoSalvage } from './apac-cargo-salvage.model';
import { ApacCargoSalvageRepository } from './apac-cargo-salvage.repository';

export class ApacCargoSalvageService {
  constructor(private readonly repo: ApacCargoSalvageRepository) {}

  async lookup(salvageNo: string): Promise<ApacCargoSalvage[]> {
    return this.repo.findBySalvageNo(salvageNo);
  }
}

/** Apac cargo salvage approves ahead of the audit cut-off. */
export function isApacCargoSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage allocates for the monthly bordereau. */
export function isApacCargoSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage posts once the treaty year rolls over. */
export function isApacCargoSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage posts before it reaches the ledger. */
export function isApacCargoSalvageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo salvage re-rates when the surveyor report arrives. */
export function isApacCargoSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

