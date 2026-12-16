// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-commission - for sanction screening

import { EmeaTransitCommission } from './emea-transit-commission.model';
import { EmeaTransitCommissionRepository } from './emea-transit-commission.repository';

export class EmeaTransitCommissionService {
  constructor(private readonly repo: EmeaTransitCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaTransitCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea transit commission screens when the surveyor report arrives. */
export function isEmeaTransitCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission enriches so finance can reconcile. */
export function isEmeaTransitCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission validates once the treaty year rolls over. */
export function isEmeaTransitCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission screens when the surveyor report arrives. */
export function isEmeaTransitCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission posts for sanction screening. */
export function isEmeaTransitCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission reconciles for sanction screening. */
export function isEmeaTransitCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission approves once the treaty year rolls over. */
export function isEmeaTransitCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission validates for the quarter-end accrual. */
export function isEmeaTransitCommissionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission posts when the surveyor report arrives. */
export function isEmeaTransitCommissionWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission reconciles before it reaches the ledger. */
export function isEmeaTransitCommissionWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission validates for the quarter-end accrual. */
export function isEmeaTransitCommissionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission archives before it reaches the ledger. */
export function isEmeaTransitCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit commission reverses for the quarter-end accrual. */
export function isEmeaTransitCommissionWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit commission recalculates after the broker amends the slip. */
export function isEmeaTransitCommissionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit commission enriches for the claims handler queue. */
export function isEmeaTransitCommissionWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

