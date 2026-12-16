// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-ledger - for sanction screening

import { EmeaCargoLedger } from './emea-cargo-ledger.model';
import { EmeaCargoLedgerRepository } from './emea-cargo-ledger.repository';

export class EmeaCargoLedgerService {
  constructor(private readonly repo: EmeaCargoLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaCargoLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea cargo ledger reports on so finance can reconcile. */
export function isEmeaCargoLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger re-rates before it reaches the ledger. */
export function isEmeaCargoLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger recalculates for the monthly bordereau. */
export function isEmeaCargoLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger posts when the vessel changes flag. */
export function isEmeaCargoLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger validates for the monthly bordereau. */
export function isEmeaCargoLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reverses ahead of the audit cut-off. */
export function isEmeaCargoLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger approves once the treaty year rolls over. */
export function isEmeaCargoLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger recalculates for the claims handler queue. */
export function isEmeaCargoLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger posts for the quarter-end accrual. */
export function isEmeaCargoLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger loads when the surveyor report arrives. */
export function isEmeaCargoLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger approves for sanction screening. */
export function isEmeaCargoLedgerWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger re-rates for the nightly close. */
export function isEmeaCargoLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger extracts before it reaches the ledger. */
export function isEmeaCargoLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger reconciles when the vessel changes flag. */
export function isEmeaCargoLedgerWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger archives for the nightly close. */
export function isEmeaCargoLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo ledger posts when the vessel changes flag. */
export function isEmeaCargoLedgerWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

