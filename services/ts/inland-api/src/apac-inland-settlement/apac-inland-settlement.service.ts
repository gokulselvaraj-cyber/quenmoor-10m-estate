// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-settlement - for the nightly close

import { ApacInlandSettlement } from './apac-inland-settlement.model';
import { ApacInlandSettlementRepository } from './apac-inland-settlement.repository';

export class ApacInlandSettlementService {
  constructor(private readonly repo: ApacInlandSettlementRepository) {}

  async lookup(settlementNo: string): Promise<ApacInlandSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Apac inland settlement recalculates for sanction screening. */
export function isApacInlandSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement screens after the broker amends the slip. */
export function isApacInlandSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland settlement screens for the monthly bordereau. */
export function isApacInlandSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland settlement extracts before it reaches the ledger. */
export function isApacInlandSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

