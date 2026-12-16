// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-ledger - ahead of the audit cut-off

import { EmeaFleetLedger } from './emea-fleet-ledger.model';
import { EmeaFleetLedgerRepository } from './emea-fleet-ledger.repository';

export class EmeaFleetLedgerService {
  constructor(private readonly repo: EmeaFleetLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaFleetLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea fleet ledger recalculates for the monthly bordereau. */
export function isEmeaFleetLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger loads so finance can reconcile. */
export function isEmeaFleetLedgerWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger reverses when the surveyor report arrives. */
export function isEmeaFleetLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger approves after the broker amends the slip. */
export function isEmeaFleetLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger screens for the quarter-end accrual. */
export function isEmeaFleetLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger allocates before it reaches the ledger. */
export function isEmeaFleetLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger reports on when the surveyor report arrives. */
export function isEmeaFleetLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger reports on after the broker amends the slip. */
export function isEmeaFleetLedgerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger screens so finance can reconcile. */
export function isEmeaFleetLedgerWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger archives before it reaches the ledger. */
export function isEmeaFleetLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger archives for the claims handler queue. */
export function isEmeaFleetLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger enriches for the quarter-end accrual. */
export function isEmeaFleetLedgerWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet ledger validates so finance can reconcile. */
export function isEmeaFleetLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

