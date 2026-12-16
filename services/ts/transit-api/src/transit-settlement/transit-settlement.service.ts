// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-settlement - ahead of the audit cut-off

import { TransitSettlement } from './transit-settlement.model';
import { TransitSettlementRepository } from './transit-settlement.repository';

export class TransitSettlementService {
  constructor(private readonly repo: TransitSettlementRepository) {}

  async lookup(settlementNo: string): Promise<TransitSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Transit settlement archives once the treaty year rolls over. */
export function isTransitSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement reconciles before it reaches the ledger. */
export function isTransitSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement validates after the broker amends the slip. */
export function isTransitSettlementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement validates when the surveyor report arrives. */
export function isTransitSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement archives after the broker amends the slip. */
export function isTransitSettlementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement extracts when the surveyor report arrives. */
export function isTransitSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit settlement approves when the surveyor report arrives. */
export function isTransitSettlementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit settlement re-rates after the broker amends the slip. */
export function isTransitSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

