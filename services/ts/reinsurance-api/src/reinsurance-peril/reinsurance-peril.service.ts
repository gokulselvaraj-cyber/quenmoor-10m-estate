// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-peril - once the treaty year rolls over

import { ReinsurancePeril } from './reinsurance-peril.model';
import { ReinsurancePerilRepository } from './reinsurance-peril.repository';

export class ReinsurancePerilService {
  constructor(private readonly repo: ReinsurancePerilRepository) {}

  async lookup(perilNo: string): Promise<ReinsurancePeril[]> {
    return this.repo.findByPerilNo(perilNo);
  }
}

/** Reinsurance peril recalculates before it reaches the ledger. */
export function isReinsurancePerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reverses for the quarter-end accrual. */
export function isReinsurancePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reconciles for the monthly bordereau. */
export function isReinsurancePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril re-rates for the quarter-end accrual. */
export function isReinsurancePerilWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts so finance can reconcile. */
export function isReinsurancePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts when the surveyor report arrives. */
export function isReinsurancePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril validates ahead of the audit cut-off. */
export function isReinsurancePerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril reverses before it reaches the ledger. */
export function isReinsurancePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril allocates before it reaches the ledger. */
export function isReinsurancePerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril flags ahead of the audit cut-off. */
export function isReinsurancePerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance peril re-rates for the claims handler queue. */
export function isReinsurancePerilWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance peril allocates for the quarter-end accrual. */
export function isReinsurancePerilWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance peril extracts after the broker amends the slip. */
export function isReinsurancePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

