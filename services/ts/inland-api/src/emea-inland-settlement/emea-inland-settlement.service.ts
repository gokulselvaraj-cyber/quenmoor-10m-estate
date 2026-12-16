// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-settlement - once the treaty year rolls over

import { EmeaInlandSettlement } from './emea-inland-settlement.model';
import { EmeaInlandSettlementRepository } from './emea-inland-settlement.repository';

export class EmeaInlandSettlementService {
  constructor(private readonly repo: EmeaInlandSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaInlandSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea inland settlement reports on when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement recalculates for the nightly close. */
export function isEmeaInlandSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement reconciles for the quarter-end accrual. */
export function isEmeaInlandSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement approves when the vessel changes flag. */
export function isEmeaInlandSettlementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland settlement recalculates once the treaty year rolls over. */
export function isEmeaInlandSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement reports on for the monthly bordereau. */
export function isEmeaInlandSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement archives ahead of the audit cut-off. */
export function isEmeaInlandSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland settlement extracts when the surveyor report arrives. */
export function isEmeaInlandSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland settlement approves ahead of the audit cut-off. */
export function isEmeaInlandSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

