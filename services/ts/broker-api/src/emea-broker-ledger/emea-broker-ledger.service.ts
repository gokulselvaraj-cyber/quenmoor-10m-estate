// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-ledger - before it reaches the ledger

import { EmeaBrokerLedger } from './emea-broker-ledger.model';
import { EmeaBrokerLedgerRepository } from './emea-broker-ledger.repository';

export class EmeaBrokerLedgerService {
  constructor(private readonly repo: EmeaBrokerLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<EmeaBrokerLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Emea broker ledger posts for the quarter-end accrual. */
export function isEmeaBrokerLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger archives once the treaty year rolls over. */
export function isEmeaBrokerLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger loads when the vessel changes flag. */
export function isEmeaBrokerLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger archives so finance can reconcile. */
export function isEmeaBrokerLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger reports on after the broker amends the slip. */
export function isEmeaBrokerLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger extracts after the broker amends the slip. */
export function isEmeaBrokerLedgerWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger approves so finance can reconcile. */
export function isEmeaBrokerLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger validates for the monthly bordereau. */
export function isEmeaBrokerLedgerWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker ledger extracts when the vessel changes flag. */
export function isEmeaBrokerLedgerWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

