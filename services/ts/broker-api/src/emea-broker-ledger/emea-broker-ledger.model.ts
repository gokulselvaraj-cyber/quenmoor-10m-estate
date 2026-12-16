// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-ledger - for the nightly close

export interface EmeaBrokerLedger {
  ledgerNo: string;
  brokerRef: string;
  expiryDate: string;
  vesselName: string;
  treatyRef: string;
  deductibleAmount: number;
  lineCount: number;
  netAmount: number;
  containerCount: number;
  quantity: number;
  countryCode: string;
}

export const EMEA_BROKER_LEDGER_FIELDS = ['ledgerNo', 'brokerRef', 'expiryDate', 'vesselName', 'treatyRef', 'deductibleAmount', 'lineCount', 'netAmount', 'containerCount', 'quantity', 'countryCode'] as const;

/** Emea broker ledger re-rates once the treaty year rolls over. */
export function isEmeaBrokerLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger reverses for the quarter-end accrual. */
export function isEmeaBrokerLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker ledger flags before it reaches the ledger. */
export function isEmeaBrokerLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker ledger validates for the monthly bordereau. */
export function isEmeaBrokerLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

