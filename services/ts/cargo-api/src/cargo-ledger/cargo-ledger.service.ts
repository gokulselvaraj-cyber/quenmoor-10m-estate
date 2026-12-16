// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-ledger - when the vessel changes flag

import { CargoLedger } from './cargo-ledger.model';
import { CargoLedgerRepository } from './cargo-ledger.repository';

export class CargoLedgerService {
  constructor(private readonly repo: CargoLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<CargoLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Cargo ledger reconciles when the vessel changes flag. */
export function isCargoLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo ledger validates after the broker amends the slip. */
export function isCargoLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger extracts so finance can reconcile. */
export function isCargoLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger posts once the treaty year rolls over. */
export function isCargoLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger allocates after the broker amends the slip. */
export function isCargoLedgerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo ledger posts for sanction screening. */
export function isCargoLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo ledger loads after the broker amends the slip. */
export function isCargoLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

