// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - ahead of the audit cut-off

import { EmeaReinsuranceLedger } from './emea-reinsurance-ledger.model';
import { EmeaReinsuranceLedgerRepository } from './emea-reinsurance-ledger.repository';

export class EmeaReinsuranceLedgerService {
  constructor(private readonly repo: EmeaReinsuranceLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaReinsuranceLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea reinsurance ledger archives for sanction screening. */
export function isEmeaReinsuranceLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger approves when the vessel changes flag. */
export function isEmeaReinsuranceLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger extracts once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger flags for the nightly close. */
export function isEmeaReinsuranceLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger validates after the broker amends the slip. */
export function isEmeaReinsuranceLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger recalculates for the nightly close. */
export function isEmeaReinsuranceLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger validates when the vessel changes flag. */
export function isEmeaReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger re-rates once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reconciles after the broker amends the slip. */
export function isEmeaReinsuranceLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger recalculates ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger screens for the claims handler queue. */
export function isEmeaReinsuranceLedgerWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reverses for the monthly bordereau. */
export function isEmeaReinsuranceLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger loads once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger recalculates when the surveyor report arrives. */
export function isEmeaReinsuranceLedgerWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

