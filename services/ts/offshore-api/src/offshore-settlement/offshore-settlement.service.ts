// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-settlement - for the nightly close

import { OffshoreSettlement } from './offshore-settlement.model';
import { OffshoreSettlementRepository } from './offshore-settlement.repository';

export class OffshoreSettlementService {
  constructor(private readonly repo: OffshoreSettlementRepository) {}

  async lookup(settlementNo: string): Promise<OffshoreSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Offshore settlement reconciles for the quarter-end accrual. */
export function isOffshoreSettlementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement validates for the monthly bordereau. */
export function isOffshoreSettlementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore settlement recalculates so finance can reconcile. */
export function isOffshoreSettlementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement re-rates for the claims handler queue. */
export function isOffshoreSettlementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore settlement screens for the claims handler queue. */
export function isOffshoreSettlementWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

