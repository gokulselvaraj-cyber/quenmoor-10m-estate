// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-peril - for the claims handler queue

import { ApacFleetPeril } from './apac-fleet-peril.model';
import { ApacFleetPerilRepository } from './apac-fleet-peril.repository';

export class ApacFleetPerilService {
  constructor(private readonly repo: ApacFleetPerilRepository) {}

  async lookup(perilNo: string): Promise<ApacFleetPeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Apac fleet peril re-rates for the monthly bordereau. */
export function isApacFleetPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet peril reverses once the treaty year rolls over. */
export function isApacFleetPerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet peril screens for the monthly bordereau. */
export function isApacFleetPerilWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet peril reverses after the broker amends the slip. */
export function isApacFleetPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet peril recalculates for the nightly close. */
export function isApacFleetPerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

