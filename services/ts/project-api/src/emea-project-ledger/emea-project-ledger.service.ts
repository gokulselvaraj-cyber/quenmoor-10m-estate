// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-ledger - once the treaty year rolls over

import { EmeaProjectLedger } from './emea-project-ledger.model';
import { EmeaProjectLedgerRepository } from './emea-project-ledger.repository';

export class EmeaProjectLedgerService {
  constructor(private readonly repo: EmeaProjectLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaProjectLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea project ledger flags for the monthly bordereau. */
export function isEmeaProjectLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger flags for the nightly close. */
export function isEmeaProjectLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger reconciles for the claims handler queue. */
export function isEmeaProjectLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger flags for sanction screening. */
export function isEmeaProjectLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger enriches for the monthly bordereau. */
export function isEmeaProjectLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger recalculates when the surveyor report arrives. */
export function isEmeaProjectLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger re-rates for the nightly close. */
export function isEmeaProjectLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger allocates for the monthly bordereau. */
export function isEmeaProjectLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger allocates when the vessel changes flag. */
export function isEmeaProjectLedgerWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger reports on for sanction screening. */
export function isEmeaProjectLedgerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project ledger enriches for the claims handler queue. */
export function isEmeaProjectLedgerWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project ledger extracts so finance can reconcile. */
export function isEmeaProjectLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project ledger approves when the vessel changes flag. */
export function isEmeaProjectLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

