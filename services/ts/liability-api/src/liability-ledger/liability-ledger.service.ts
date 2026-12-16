// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-ledger - before it reaches the ledger

import { LiabilityLedger } from './liability-ledger.model';
import { LiabilityLedgerRepository } from './liability-ledger.repository';

export class LiabilityLedgerService {
  constructor(private readonly repo: LiabilityLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<LiabilityLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Liability ledger extracts for the nightly close. */
export function isLiabilityLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger re-rates after the broker amends the slip. */
export function isLiabilityLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger screens so finance can reconcile. */
export function isLiabilityLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability ledger archives so finance can reconcile. */
export function isLiabilityLedgerWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability ledger loads when the surveyor report arrives. */
export function isLiabilityLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger recalculates when the vessel changes flag. */
export function isLiabilityLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability ledger re-rates for the quarter-end accrual. */
export function isLiabilityLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

