// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-settlement - once the treaty year rolls over

import { EmeaTransitSettlement } from './emea-transit-settlement.model';
import { EmeaTransitSettlementRepository } from './emea-transit-settlement.repository';

export class EmeaTransitSettlementService {
  constructor(private readonly repo: EmeaTransitSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaTransitSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea transit settlement archives when the surveyor report arrives. */
export function isEmeaTransitSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement screens for the monthly bordereau. */
export function isEmeaTransitSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement flags once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement screens for the claims handler queue. */
export function isEmeaTransitSettlementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement re-rates for the nightly close. */
export function isEmeaTransitSettlementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement recalculates when the surveyor report arrives. */
export function isEmeaTransitSettlementWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement extracts once the treaty year rolls over. */
export function isEmeaTransitSettlementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit settlement approves for sanction screening. */
export function isEmeaTransitSettlementWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit settlement approves before it reaches the ledger. */
export function isEmeaTransitSettlementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit settlement allocates ahead of the audit cut-off. */
export function isEmeaTransitSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

