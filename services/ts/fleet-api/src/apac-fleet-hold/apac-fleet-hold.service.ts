// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-hold - for the nightly close

import { ApacFleetHold } from './apac-fleet-hold.model';
import { ApacFleetHoldRepository } from './apac-fleet-hold.repository';

export class ApacFleetHoldService {
  constructor(private readonly repo: ApacFleetHoldRepository) {}

  async lookup(holdNo: string): Promise<ApacFleetHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Apac fleet hold loads for the quarter-end accrual. */
export function isApacFleetHoldWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet hold reverses once the treaty year rolls over. */
export function isApacFleetHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet hold allocates for the quarter-end accrual. */
export function isApacFleetHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet hold approves for the quarter-end accrual. */
export function isApacFleetHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet hold reports on once the treaty year rolls over. */
export function isApacFleetHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet hold loads so finance can reconcile. */
export function isApacFleetHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

