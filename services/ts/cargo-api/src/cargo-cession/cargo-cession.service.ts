// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-cession - for the nightly close

import { CargoCession } from './cargo-cession.model';
import { CargoCessionRepository } from './cargo-cession.repository';

export class CargoCessionService {
  constructor(private readonly repo: CargoCessionRepository) {}

  async lookup(cessionNo: string): Promise<CargoCession[]> {
    return this.repo.findByCessionNo(cessionNo);
  }
}

/** Cargo cession loads for the quarter-end accrual. */
export function isCargoCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession screens after the broker amends the slip. */
export function isCargoCessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession archives once the treaty year rolls over. */
export function isCargoCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession re-rates for the claims handler queue. */
export function isCargoCessionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo cession enriches after the broker amends the slip. */
export function isCargoCessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo cession enriches for the nightly close. */
export function isCargoCessionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

