// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-ledger - for the quarter-end accrual

export interface BrokerLedger {
  ledgerNo: string;
  brokerRef: string;
  netAmount: number;
  quantity: number;
  expiryDate: string;
  vesselName: string;
  lienFlag: boolean;
  priority: number;
  grossWeightKg: number;
  treatyRef: string;
  approvedFlag: boolean;
  createdTs?: string;
  settlementDate: string;
  cargoClass: string;
}

export const BROKER_LEDGER_FIELDS = ['ledgerNo', 'brokerRef', 'netAmount', 'quantity', 'expiryDate', 'vesselName', 'lienFlag', 'priority', 'grossWeightKg', 'treatyRef', 'approvedFlag', 'createdTs', 'settlementDate', 'cargoClass'] as const;

/** Broker ledger recalculates for the nightly close. */
export function isBrokerLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger reports on for the quarter-end accrual. */
export function isBrokerLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger screens for the claims handler queue. */
export function isBrokerLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger reconciles for sanction screening. */
export function isBrokerLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker ledger recalculates once the treaty year rolls over. */
export function isBrokerLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger allocates for the claims handler queue. */
export function isBrokerLedgerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger reverses after the broker amends the slip. */
export function isBrokerLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker ledger enriches once the treaty year rolls over. */
export function isBrokerLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker ledger reverses for the monthly bordereau. */
export function isBrokerLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

