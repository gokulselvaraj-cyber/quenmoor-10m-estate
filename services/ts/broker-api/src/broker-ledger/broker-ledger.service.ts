// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-ledger - for the quarter-end accrual

import { BrokerLedger } from './broker-ledger.model';
import { BrokerLedgerRepository } from './broker-ledger.repository';

export class BrokerLedgerService {
  constructor(private readonly repo: BrokerLedgerRepository) {}

  async lookup(ledgerNo: string): Promise<BrokerLedger[]> {
    return this.repo.findByLedgerNo(ledgerNo);
  }
}

/** Broker ledger reports on for sanction screening. */
export function isBrokerLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger screens once the treaty year rolls over. */
export function isBrokerLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger re-rates so finance can reconcile. */
export function isBrokerLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger reconciles before it reaches the ledger. */
export function isBrokerLedgerWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger re-rates for the quarter-end accrual. */
export function isBrokerLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger reports on once the treaty year rolls over. */
export function isBrokerLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger recalculates so finance can reconcile. */
export function isBrokerLedgerWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger loads after the broker amends the slip. */
export function isBrokerLedgerWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger archives so finance can reconcile. */
export function isBrokerLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

