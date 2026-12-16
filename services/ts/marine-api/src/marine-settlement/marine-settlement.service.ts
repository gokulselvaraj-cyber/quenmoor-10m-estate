// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-settlement - for the nightly close

import { MarineSettlement } from './marine-settlement.model';
import { MarineSettlementRepository } from './marine-settlement.repository';

export class MarineSettlementService {
  constructor(private readonly repo: MarineSettlementRepository) {}

  async lookup(settlementNo: string): Promise<MarineSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Marine settlement approves for the claims handler queue. */
export function isMarineSettlementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement validates when the vessel changes flag. */
export function isMarineSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement archives after the broker amends the slip. */
export function isMarineSettlementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine settlement reconciles for the nightly close. */
export function isMarineSettlementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement reverses for the nightly close. */
export function isMarineSettlementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement posts for the quarter-end accrual. */
export function isMarineSettlementWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement archives after the broker amends the slip. */
export function isMarineSettlementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine settlement posts when the vessel changes flag. */
export function isMarineSettlementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine settlement reconciles when the surveyor report arrives. */
export function isMarineSettlementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

