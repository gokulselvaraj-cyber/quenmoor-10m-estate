// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-slip - once the treaty year rolls over

import { ReinsuranceSlip } from './reinsurance-slip.model';
import { ReinsuranceSlipRepository } from './reinsurance-slip.repository';

export class ReinsuranceSlipService {
  constructor(private readonly repo: ReinsuranceSlipRepository) {}

  async lookup(slipNo: string): Promise<ReinsuranceSlip[]> {
    return this.repo.findBySlipNo(slipNo);
  }
}

/** Reinsurance slip allocates for the claims handler queue. */
export function isReinsuranceSlipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip loads once the treaty year rolls over. */
export function isReinsuranceSlipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip flags for sanction screening. */
export function isReinsuranceSlipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip flags for the nightly close. */
export function isReinsuranceSlipWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip archives so finance can reconcile. */
export function isReinsuranceSlipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip archives once the treaty year rolls over. */
export function isReinsuranceSlipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip validates once the treaty year rolls over. */
export function isReinsuranceSlipWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip allocates after the broker amends the slip. */
export function isReinsuranceSlipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance slip posts for sanction screening. */
export function isReinsuranceSlipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance slip extracts for the monthly bordereau. */
export function isReinsuranceSlipWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance slip recalculates for the quarter-end accrual. */
export function isReinsuranceSlipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

