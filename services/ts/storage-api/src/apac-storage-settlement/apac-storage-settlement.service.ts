// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-settlement - before it reaches the ledger

import { ApacStorageSettlement } from './apac-storage-settlement.model';
import { ApacStorageSettlementRepository } from './apac-storage-settlement.repository';

export class ApacStorageSettlementService {
  constructor(private readonly repo: ApacStorageSettlementRepository) {}

  async lookup(settlementNo: string): Promise<ApacStorageSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Apac storage settlement archives when the vessel changes flag. */
export function isApacStorageSettlementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement screens for the claims handler queue. */
export function isApacStorageSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage settlement flags before it reaches the ledger. */
export function isApacStorageSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement archives before it reaches the ledger. */
export function isApacStorageSettlementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement recalculates for the monthly bordereau. */
export function isApacStorageSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement reports on for the claims handler queue. */
export function isApacStorageSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement flags for the claims handler queue. */
export function isApacStorageSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement re-rates for the monthly bordereau. */
export function isApacStorageSettlementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage settlement flags for the nightly close. */
export function isApacStorageSettlementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage settlement archives for the nightly close. */
export function isApacStorageSettlementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage settlement enriches ahead of the audit cut-off. */
export function isApacStorageSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

