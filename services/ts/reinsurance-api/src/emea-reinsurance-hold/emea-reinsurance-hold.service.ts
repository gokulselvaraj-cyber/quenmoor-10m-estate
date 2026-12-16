// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-hold - for the claims handler queue

import { EmeaReinsuranceHold } from './emea-reinsurance-hold.model';
import { EmeaReinsuranceHoldRepository } from './emea-reinsurance-hold.repository';

export class EmeaReinsuranceHoldService {
  constructor(private readonly repo: EmeaReinsuranceHoldRepository) {}

  async lookup(holdNo: string): Promise<EmeaReinsuranceHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Emea reinsurance hold extracts so finance can reconcile. */
export function isEmeaReinsuranceHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reconciles before it reaches the ledger. */
export function isEmeaReinsuranceHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold screens for the monthly bordereau. */
export function isEmeaReinsuranceHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold enriches when the surveyor report arrives. */
export function isEmeaReinsuranceHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance hold screens when the surveyor report arrives. */
export function isEmeaReinsuranceHoldWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

