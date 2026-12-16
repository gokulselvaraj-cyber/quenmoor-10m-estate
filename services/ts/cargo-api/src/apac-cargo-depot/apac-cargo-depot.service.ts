// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-depot - once the treaty year rolls over

import { ApacCargoDepot } from './apac-cargo-depot.model';
import { ApacCargoDepotRepository } from './apac-cargo-depot.repository';

export class ApacCargoDepotService {
  constructor(private readonly repo: ApacCargoDepotRepository) {}

  async lookup(depotNo: string): Promise<ApacCargoDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Apac cargo depot allocates after the broker amends the slip. */
export function isApacCargoDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo depot screens when the surveyor report arrives. */
export function isApacCargoDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo depot validates for the nightly close. */
export function isApacCargoDepotWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo depot recalculates for the nightly close. */
export function isApacCargoDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

