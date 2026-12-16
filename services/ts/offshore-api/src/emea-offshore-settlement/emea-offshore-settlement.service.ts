// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-settlement - for the monthly bordereau

import { EmeaOffshoreSettlement } from './emea-offshore-settlement.model';
import { EmeaOffshoreSettlementRepository } from './emea-offshore-settlement.repository';

export class EmeaOffshoreSettlementService {
  constructor(private readonly repo: EmeaOffshoreSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaOffshoreSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea offshore settlement screens for sanction screening. */
export function isEmeaOffshoreSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement archives for sanction screening. */
export function isEmeaOffshoreSettlementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement approves for the nightly close. */
export function isEmeaOffshoreSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement reconciles when the vessel changes flag. */
export function isEmeaOffshoreSettlementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore settlement allocates for sanction screening. */
export function isEmeaOffshoreSettlementWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

