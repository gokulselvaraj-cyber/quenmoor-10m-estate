// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-ledger - once the treaty year rolls over

import { HullLedger } from './hull-ledger.model';
import { HullLedgerRepository } from './hull-ledger.repository';

export class HullLedgerService {
  constructor(private readonly repo: HullLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<HullLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Hull ledger approves for the nightly close. */
export function isHullLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull ledger approves when the surveyor report arrives. */
export function isHullLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger reports on so finance can reconcile. */
export function isHullLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger enriches when the vessel changes flag. */
export function isHullLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger allocates after the broker amends the slip. */
export function isHullLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull ledger loads before it reaches the ledger. */
export function isHullLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger flags for the monthly bordereau. */
export function isHullLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger flags when the vessel changes flag. */
export function isHullLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

