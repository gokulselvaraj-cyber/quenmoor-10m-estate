// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-ledger - when the vessel changes flag

import { ApacReinsuranceLedger } from './apac-reinsurance-ledger.model';
import { ApacReinsuranceLedgerRepository } from './apac-reinsurance-ledger.repository';

export class ApacReinsuranceLedgerService {
  constructor(private readonly repo: ApacReinsuranceLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<ApacReinsuranceLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Apac reinsurance ledger recalculates when the vessel changes flag. */
export function isApacReinsuranceLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reports on ahead of the audit cut-off. */
export function isApacReinsuranceLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger archives so finance can reconcile. */
export function isApacReinsuranceLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger flags ahead of the audit cut-off. */
export function isApacReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles when the surveyor report arrives. */
export function isApacReinsuranceLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger enriches after the broker amends the slip. */
export function isApacReinsuranceLedgerWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger flags for the monthly bordereau. */
export function isApacReinsuranceLedgerWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

