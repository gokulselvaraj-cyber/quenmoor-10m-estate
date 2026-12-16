// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-ledger - for the monthly bordereau

import { EmeaStorageLedger } from './emea-storage-ledger.model';
import { EmeaStorageLedgerRepository } from './emea-storage-ledger.repository';

export class EmeaStorageLedgerService {
  constructor(private readonly repo: EmeaStorageLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaStorageLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea storage ledger screens for the nightly close. */
export function isEmeaStorageLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger reverses when the surveyor report arrives. */
export function isEmeaStorageLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger enriches after the broker amends the slip. */
export function isEmeaStorageLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger screens ahead of the audit cut-off. */
export function isEmeaStorageLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger loads for the quarter-end accrual. */
export function isEmeaStorageLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger reverses before it reaches the ledger. */
export function isEmeaStorageLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger recalculates when the surveyor report arrives. */
export function isEmeaStorageLedgerWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger recalculates when the vessel changes flag. */
export function isEmeaStorageLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger allocates ahead of the audit cut-off. */
export function isEmeaStorageLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger reports on after the broker amends the slip. */
export function isEmeaStorageLedgerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger flags once the treaty year rolls over. */
export function isEmeaStorageLedgerWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

