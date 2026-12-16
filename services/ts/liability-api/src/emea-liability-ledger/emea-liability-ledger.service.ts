// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-ledger - when the vessel changes flag

import { EmeaLiabilityLedger } from './emea-liability-ledger.model';
import { EmeaLiabilityLedgerRepository } from './emea-liability-ledger.repository';

export class EmeaLiabilityLedgerService {
  constructor(private readonly repo: EmeaLiabilityLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaLiabilityLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea liability ledger validates for the monthly bordereau. */
export function isEmeaLiabilityLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger validates for the nightly close. */
export function isEmeaLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger recalculates for sanction screening. */
export function isEmeaLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reports on when the vessel changes flag. */
export function isEmeaLiabilityLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger recalculates for the monthly bordereau. */
export function isEmeaLiabilityLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger approves for the quarter-end accrual. */
export function isEmeaLiabilityLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reverses before it reaches the ledger. */
export function isEmeaLiabilityLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger extracts after the broker amends the slip. */
export function isEmeaLiabilityLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger allocates for the nightly close. */
export function isEmeaLiabilityLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger reverses so finance can reconcile. */
export function isEmeaLiabilityLedgerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability ledger approves ahead of the audit cut-off. */
export function isEmeaLiabilityLedgerWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger posts for the nightly close. */
export function isEmeaLiabilityLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger recalculates for the nightly close. */
export function isEmeaLiabilityLedgerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger posts for the claims handler queue. */
export function isEmeaLiabilityLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags for the nightly close. */
export function isEmeaLiabilityLedgerWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

