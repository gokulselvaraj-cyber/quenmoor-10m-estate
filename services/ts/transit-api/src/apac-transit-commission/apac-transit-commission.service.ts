// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-commission - once the treaty year rolls over

import { ApacTransitCommission } from './apac-transit-commission.model';
import { ApacTransitCommissionRepository } from './apac-transit-commission.repository';

export class ApacTransitCommissionService {
  constructor(private readonly repo: ApacTransitCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacTransitCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac transit commission flags when the surveyor report arrives. */
export function isApacTransitCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission reverses before it reaches the ledger. */
export function isApacTransitCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit commission posts so finance can reconcile. */
export function isApacTransitCommissionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit commission recalculates when the surveyor report arrives. */
export function isApacTransitCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

