// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-commission - for the claims handler queue

import { ApacLiabilityCommission } from './apac-liability-commission.model';
import { ApacLiabilityCommissionRepository } from './apac-liability-commission.repository';

export class ApacLiabilityCommissionService {
  constructor(private readonly repo: ApacLiabilityCommissionRepository) {}

  async lookup(commissionNo: string): Promise<ApacLiabilityCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Apac liability commission extracts so finance can reconcile. */
export function isApacLiabilityCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability commission archives when the vessel changes flag. */
export function isApacLiabilityCommissionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission reports on so finance can reconcile. */
export function isApacLiabilityCommissionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability commission flags for sanction screening. */
export function isApacLiabilityCommissionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

