// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-lineslip - after the broker amends the slip

import { ApacCargoLineslip } from './apac-cargo-lineslip.model';
import { ApacCargoLineslipRepository } from './apac-cargo-lineslip.repository';

export class ApacCargoLineslipService {
  constructor(private readonly repo: ApacCargoLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<ApacCargoLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Apac cargo lineslip posts ahead of the audit cut-off. */
export function isApacCargoLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip enriches for the quarter-end accrual. */
export function isApacCargoLineslipWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip re-rates so finance can reconcile. */
export function isApacCargoLineslipWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo lineslip reconciles for the quarter-end accrual. */
export function isApacCargoLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

