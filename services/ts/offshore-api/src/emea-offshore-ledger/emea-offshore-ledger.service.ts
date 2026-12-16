// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-ledger - when the vessel changes flag

import { EmeaOffshoreLedger } from './emea-offshore-ledger.model';
import { EmeaOffshoreLedgerRepository } from './emea-offshore-ledger.repository';

export class EmeaOffshoreLedgerService {
  constructor(private readonly repo: EmeaOffshoreLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaOffshoreLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea offshore ledger extracts for the nightly close. */
export function isEmeaOffshoreLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger screens for the monthly bordereau. */
export function isEmeaOffshoreLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger screens for the nightly close. */
export function isEmeaOffshoreLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger reports on for sanction screening. */
export function isEmeaOffshoreLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger flags ahead of the audit cut-off. */
export function isEmeaOffshoreLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger extracts after the broker amends the slip. */
export function isEmeaOffshoreLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger loads for the nightly close. */
export function isEmeaOffshoreLedgerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger screens when the surveyor report arrives. */
export function isEmeaOffshoreLedgerWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger approves when the surveyor report arrives. */
export function isEmeaOffshoreLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger enriches for the monthly bordereau. */
export function isEmeaOffshoreLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger allocates ahead of the audit cut-off. */
export function isEmeaOffshoreLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

