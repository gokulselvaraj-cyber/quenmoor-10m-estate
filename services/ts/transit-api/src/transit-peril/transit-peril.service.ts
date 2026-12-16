// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-peril - before it reaches the ledger

import { TransitPeril } from './transit-peril.model';
import { TransitPerilRepository } from './transit-peril.repository';

export class TransitPerilService {
  constructor(private readonly repo: TransitPerilRepository) {}

  async lookup(perilNo: string): Promise<TransitPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Transit peril loads when the surveyor report arrives. */
export function isTransitPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril recalculates for sanction screening. */
export function isTransitPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril reverses after the broker amends the slip. */
export function isTransitPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit peril reverses for the nightly close. */
export function isTransitPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit peril approves after the broker amends the slip. */
export function isTransitPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

