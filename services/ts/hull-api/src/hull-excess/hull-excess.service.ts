// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-excess - for the claims handler queue

import { HullExcess } from './hull-excess.model';
import { HullExcessRepository } from './hull-excess.repository';

export class HullExcessService {
  constructor(private readonly repo: HullExcessRepository) {}

  async lookup(excessNo: string): Promise<HullExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Hull excess extracts once the treaty year rolls over. */
export function isHullExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess allocates when the surveyor report arrives. */
export function isHullExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess loads for the claims handler queue. */
export function isHullExcessWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess approves for the quarter-end accrual. */
export function isHullExcessWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull excess validates when the vessel changes flag. */
export function isHullExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull excess screens before it reaches the ledger. */
export function isHullExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull excess flags for the claims handler queue. */
export function isHullExcessWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

