// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-depot - when the vessel changes flag

import { ReinsuranceDepot } from './reinsurance-depot.model';
import { ReinsuranceDepotRepository } from './reinsurance-depot.repository';

export class ReinsuranceDepotService {
  constructor(private readonly repo: ReinsuranceDepotRepository) {}

  async lookup(depotNo: string): Promise<ReinsuranceDepot[]> {
    return this.repo.findByDepotNo(depotNo);
  }
}

/** Reinsurance depot reconciles before it reaches the ledger. */
export function isReinsuranceDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot flags after the broker amends the slip. */
export function isReinsuranceDepotWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot posts before it reaches the ledger. */
export function isReinsuranceDepotWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot enriches after the broker amends the slip. */
export function isReinsuranceDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot reports on for sanction screening. */
export function isReinsuranceDepotWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot loads for the quarter-end accrual. */
export function isReinsuranceDepotWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot loads for the monthly bordereau. */
export function isReinsuranceDepotWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance depot extracts after the broker amends the slip. */
export function isReinsuranceDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance depot posts after the broker amends the slip. */
export function isReinsuranceDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

