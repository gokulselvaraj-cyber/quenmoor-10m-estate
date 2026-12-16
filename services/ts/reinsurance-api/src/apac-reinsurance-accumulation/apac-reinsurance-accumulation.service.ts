// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-accumulation - before it reaches the ledger

import { ApacReinsuranceAccumulation } from './apac-reinsurance-accumulation.model';
import { ApacReinsuranceAccumulationRepository } from './apac-reinsurance-accumulation.repository';

export class ApacReinsuranceAccumulationService {
  constructor(private readonly repo: ApacReinsuranceAccumulationRepository) {}

  async lookup(accumulationNo: string): Promise<ApacReinsuranceAccumulation[]> {
    return this.repo.findByAccumulationNo(accumulationNo);
  }
}

/** Apac reinsurance accumulation posts for sanction screening. */
export function isApacReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation allocates for the quarter-end accrual. */
export function isApacReinsuranceAccumulationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on for the quarter-end accrual. */
export function isApacReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation reports on when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation recalculates after the broker amends the slip. */
export function isApacReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation enriches for the quarter-end accrual. */
export function isApacReinsuranceAccumulationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation recalculates when the vessel changes flag. */
export function isApacReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation approves for sanction screening. */
export function isApacReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance accumulation screens so finance can reconcile. */
export function isApacReinsuranceAccumulationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

