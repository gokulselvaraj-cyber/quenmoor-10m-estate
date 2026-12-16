// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-lineslip - after the broker amends the slip

import { HullLineslip } from './hull-lineslip.model';
import { HullLineslipRepository } from './hull-lineslip.repository';

export class HullLineslipService {
  constructor(private readonly repo: HullLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<HullLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Hull lineslip validates when the surveyor report arrives. */
export function isHullLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip flags once the treaty year rolls over. */
export function isHullLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull lineslip screens for the quarter-end accrual. */
export function isHullLineslipWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull lineslip approves once the treaty year rolls over. */
export function isHullLineslipWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull lineslip re-rates for the quarter-end accrual. */
export function isHullLineslipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

