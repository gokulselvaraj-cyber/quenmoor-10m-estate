// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-commission - for the claims handler queue

import { EmeaOffshoreCommission } from './emea-offshore-commission.model';
import { EmeaOffshoreCommissionRepository } from './emea-offshore-commission.repository';

export class EmeaOffshoreCommissionService {
  constructor(private readonly repo: EmeaOffshoreCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaOffshoreCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea offshore commission allocates when the vessel changes flag. */
export function isEmeaOffshoreCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission posts for sanction screening. */
export function isEmeaOffshoreCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission enriches for the monthly bordereau. */
export function isEmeaOffshoreCommissionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore commission recalculates for sanction screening. */
export function isEmeaOffshoreCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore commission flags before it reaches the ledger. */
export function isEmeaOffshoreCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission re-rates for the nightly close. */
export function isEmeaOffshoreCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission recalculates for the claims handler queue. */
export function isEmeaOffshoreCommissionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore commission extracts for the quarter-end accrual. */
export function isEmeaOffshoreCommissionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission reverses so finance can reconcile. */
export function isEmeaOffshoreCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore commission reverses for the monthly bordereau. */
export function isEmeaOffshoreCommissionWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

