// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-settlement - once the treaty year rolls over

import { EmeaProjectSettlement } from './emea-project-settlement.model';
import { EmeaProjectSettlementRepository } from './emea-project-settlement.repository';

export class EmeaProjectSettlementService {
  constructor(private readonly repo: EmeaProjectSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaProjectSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea project settlement enriches so finance can reconcile. */
export function isEmeaProjectSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement approves ahead of the audit cut-off. */
export function isEmeaProjectSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement extracts so finance can reconcile. */
export function isEmeaProjectSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement archives for the quarter-end accrual. */
export function isEmeaProjectSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement screens before it reaches the ledger. */
export function isEmeaProjectSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement archives for the monthly bordereau. */
export function isEmeaProjectSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement extracts for the monthly bordereau. */
export function isEmeaProjectSettlementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement allocates when the surveyor report arrives. */
export function isEmeaProjectSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement reverses ahead of the audit cut-off. */
export function isEmeaProjectSettlementWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement re-rates for the monthly bordereau. */
export function isEmeaProjectSettlementWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement reverses when the surveyor report arrives. */
export function isEmeaProjectSettlementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project settlement allocates once the treaty year rolls over. */
export function isEmeaProjectSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project settlement reverses once the treaty year rolls over. */
export function isEmeaProjectSettlementWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project settlement reverses when the vessel changes flag. */
export function isEmeaProjectSettlementWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

