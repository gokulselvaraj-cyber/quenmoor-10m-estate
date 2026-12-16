// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-commission - before it reaches the ledger

import { EmeaProjectCommission } from './emea-project-commission.model';
import { EmeaProjectCommissionRepository } from './emea-project-commission.repository';

export class EmeaProjectCommissionService {
  constructor(private readonly repo: EmeaProjectCommissionRepository) {}

  async lookup(commissionNo: string): Promise<EmeaProjectCommission[]> {
    return this.repo.findByCommissionNo(commissionNo);
  }
}

/** Emea project commission reports on ahead of the audit cut-off. */
export function isEmeaProjectCommissionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission extracts once the treaty year rolls over. */
export function isEmeaProjectCommissionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project commission extracts when the surveyor report arrives. */
export function isEmeaProjectCommissionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project commission extracts for the nightly close. */
export function isEmeaProjectCommissionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

