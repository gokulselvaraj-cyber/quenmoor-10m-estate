// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-adjuster - before it reaches the ledger

import { ReinsuranceAdjuster } from './reinsurance-adjuster.model';
import { ReinsuranceAdjusterRepository } from './reinsurance-adjuster.repository';

export class ReinsuranceAdjusterService {
  constructor(private readonly repo: ReinsuranceAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<ReinsuranceAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Reinsurance adjuster archives for the claims handler queue. */
export function isReinsuranceAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster reports on once the treaty year rolls over. */
export function isReinsuranceAdjusterWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster reports on for the claims handler queue. */
export function isReinsuranceAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance adjuster extracts ahead of the audit cut-off. */
export function isReinsuranceAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

