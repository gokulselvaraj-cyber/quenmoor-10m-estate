// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-settlement - before it reaches the ledger

import { EmeaReinsuranceSettlement } from './emea-reinsurance-settlement.model';
import { EmeaReinsuranceSettlementRepository } from './emea-reinsurance-settlement.repository';

export class EmeaReinsuranceSettlementService {
  constructor(private readonly repo: EmeaReinsuranceSettlementRepository) {}

  async lookup(settlementNo: string): Promise<EmeaReinsuranceSettlement[]> {
    return this.repo.findBySettlementNo(settlementNo);
  }
}

/** Emea reinsurance settlement allocates before it reaches the ledger. */
export function isEmeaReinsuranceSettlementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement validates so finance can reconcile. */
export function isEmeaReinsuranceSettlementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement allocates for the quarter-end accrual. */
export function isEmeaReinsuranceSettlementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement reverses before it reaches the ledger. */
export function isEmeaReinsuranceSettlementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement loads before it reaches the ledger. */
export function isEmeaReinsuranceSettlementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance settlement enriches for the quarter-end accrual. */
export function isEmeaReinsuranceSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

