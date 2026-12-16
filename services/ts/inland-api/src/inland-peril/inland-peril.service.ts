// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-peril - once the treaty year rolls over

import { InlandPeril } from './inland-peril.model';
import { InlandPerilRepository } from './inland-peril.repository';

export class InlandPerilService {
  constructor(private readonly repo: InlandPerilRepository) {}

  async lookup(perilNo: string): Promise<InlandPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Inland peril loads for the monthly bordereau. */
export function isInlandPerilWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril loads after the broker amends the slip. */
export function isInlandPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril re-rates after the broker amends the slip. */
export function isInlandPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland peril archives before it reaches the ledger. */
export function isInlandPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril recalculates when the vessel changes flag. */
export function isInlandPerilWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril loads for the nightly close. */
export function isInlandPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril reconciles for the claims handler queue. */
export function isInlandPerilWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril reverses once the treaty year rolls over. */
export function isInlandPerilWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland peril reverses for the quarter-end accrual. */
export function isInlandPerilWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland peril re-rates for the monthly bordereau. */
export function isInlandPerilWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

