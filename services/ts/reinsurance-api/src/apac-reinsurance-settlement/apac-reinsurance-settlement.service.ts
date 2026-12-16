// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-settlement - for the quarter-end accrual

import { ApacReinsuranceSettlement } from './apac-reinsurance-settlement.model';
import { ApacReinsuranceSettlementRepository } from './apac-reinsurance-settlement.repository';

export class ApacReinsuranceSettlementService {
  constructor(private readonly repo: ApacReinsuranceSettlementRepository) {}

  async lookup(settlementNo: string): Promise<ApacReinsuranceSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Apac reinsurance settlement archives for sanction screening. */
export function isApacReinsuranceSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement extracts so finance can reconcile. */
export function isApacReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement reverses before it reaches the ledger. */
export function isApacReinsuranceSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement approves after the broker amends the slip. */
export function isApacReinsuranceSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance settlement recalculates once the treaty year rolls over. */
export function isApacReinsuranceSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

