// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-commission - when the surveyor report arrives

import { MarineCommission } from './marine-commission.model';
import { MarineCommissionRepository } from './marine-commission.repository';

export class MarineCommissionService {
  constructor(private readonly repo: MarineCommissionRepository) {}

  async lookup(commissionNo: string): Promise<MarineCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Marine commission reconciles after the broker amends the slip. */
export function isMarineCommissionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission reverses for sanction screening. */
export function isMarineCommissionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine commission allocates for the quarter-end accrual. */
export function isMarineCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine commission flags for the claims handler queue. */
export function isMarineCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

