// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-ledger - before it reaches the ledger

import { ApacLiabilityLedger } from './apac-liability-ledger.model';
import { ApacLiabilityLedgerRepository } from './apac-liability-ledger.repository';

export class ApacLiabilityLedgerService {
  constructor(private readonly repo: ApacLiabilityLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacLiabilityLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac liability ledger reports on after the broker amends the slip. */
export function isApacLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reports on for the claims handler queue. */
export function isApacLiabilityLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger re-rates for the monthly bordereau. */
export function isApacLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger extracts for the nightly close. */
export function isApacLiabilityLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger recalculates ahead of the audit cut-off. */
export function isApacLiabilityLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger allocates for the nightly close. */
export function isApacLiabilityLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger allocates ahead of the audit cut-off. */
export function isApacLiabilityLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reverses for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger screens for sanction screening. */
export function isApacLiabilityLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger validates for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger enriches for the monthly bordereau. */
export function isApacLiabilityLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger screens when the vessel changes flag. */
export function isApacLiabilityLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger archives after the broker amends the slip. */
export function isApacLiabilityLedgerWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger flags for the nightly close. */
export function isApacLiabilityLedgerWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger loads for the monthly bordereau. */
export function isApacLiabilityLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

