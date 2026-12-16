// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-settlement - after the broker amends the slip

import { EmeaCargoSettlement } from './emea-cargo-settlement.model';
import { EmeaCargoSettlementRepository } from './emea-cargo-settlement.repository';

export class EmeaCargoSettlementService {
  constructor(private readonly repo: EmeaCargoSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaCargoSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea cargo settlement reconciles for sanction screening. */
export function isEmeaCargoSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement enriches after the broker amends the slip. */
export function isEmeaCargoSettlementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement recalculates for sanction screening. */
export function isEmeaCargoSettlementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement extracts for the quarter-end accrual. */
export function isEmeaCargoSettlementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement archives before it reaches the ledger. */
export function isEmeaCargoSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement enriches before it reaches the ledger. */
export function isEmeaCargoSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement archives for sanction screening. */
export function isEmeaCargoSettlementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement loads before it reaches the ledger. */
export function isEmeaCargoSettlementWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement reports on for the monthly bordereau. */
export function isEmeaCargoSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement reports on after the broker amends the slip. */
export function isEmeaCargoSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo settlement posts once the treaty year rolls over. */
export function isEmeaCargoSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

