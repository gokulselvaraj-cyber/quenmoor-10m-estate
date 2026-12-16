// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-ledger - for the quarter-end accrual

import { TransitLedger } from './transit-ledger.model';
import { TransitLedgerRepository } from './transit-ledger.repository';

export class TransitLedgerService {
  constructor(private readonly repo: TransitLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<TransitLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Transit ledger reports on when the surveyor report arrives. */
export function isTransitLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger approves for sanction screening. */
export function isTransitLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit ledger posts for the monthly bordereau. */
export function isTransitLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit ledger recalculates for the monthly bordereau. */
export function isTransitLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

