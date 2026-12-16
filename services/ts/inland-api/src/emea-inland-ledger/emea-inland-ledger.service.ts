// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-ledger - once the treaty year rolls over

import { EmeaInlandLedger } from './emea-inland-ledger.model';
import { EmeaInlandLedgerRepository } from './emea-inland-ledger.repository';

export class EmeaInlandLedgerService {
  constructor(private readonly repo: EmeaInlandLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaInlandLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea inland ledger allocates for sanction screening. */
export function isEmeaInlandLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland ledger approves when the surveyor report arrives. */
export function isEmeaInlandLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger loads after the broker amends the slip. */
export function isEmeaInlandLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger allocates once the treaty year rolls over. */
export function isEmeaInlandLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger approves ahead of the audit cut-off. */
export function isEmeaInlandLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger posts for the claims handler queue. */
export function isEmeaInlandLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger reverses when the surveyor report arrives. */
export function isEmeaInlandLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland ledger reports on ahead of the audit cut-off. */
export function isEmeaInlandLedgerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland ledger loads for sanction screening. */
export function isEmeaInlandLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger reverses ahead of the audit cut-off. */
export function isEmeaInlandLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger allocates for the claims handler queue. */
export function isEmeaInlandLedgerWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger screens before it reaches the ledger. */
export function isEmeaInlandLedgerWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger extracts when the surveyor report arrives. */
export function isEmeaInlandLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

