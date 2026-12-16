// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-commission - after the broker amends the slip

import { EmeaLiabilityCommission } from './emea-liability-commission.model';
import { EmeaLiabilityCommissionRepository } from './emea-liability-commission.repository';

export class EmeaLiabilityCommissionService {
  constructor(private readonly repo: EmeaLiabilityCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaLiabilityCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea liability commission allocates after the broker amends the slip. */
export function isEmeaLiabilityCommissionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission validates when the surveyor report arrives. */
export function isEmeaLiabilityCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission re-rates for sanction screening. */
export function isEmeaLiabilityCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability commission archives for the quarter-end accrual. */
export function isEmeaLiabilityCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability commission enriches for the monthly bordereau. */
export function isEmeaLiabilityCommissionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

