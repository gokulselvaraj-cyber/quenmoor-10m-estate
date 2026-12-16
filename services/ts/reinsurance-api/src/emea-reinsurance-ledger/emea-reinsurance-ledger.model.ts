// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - for sanction screening

export interface EmeaReinsuranceLedger {
  ledgerNo: string;
  reinsuranceRef: string;
  lienFlag: boolean;
  treatyRef: string;
  surveyorRef: string;
  effectiveDate: string;
  createdTs?: string;
  portOfLoading: string;
  netAmount: number;
  cancelledFlag: boolean;
  brokerRef: string;
  quantity: number;
}

export const EMEA_REINSURANCE_LEDGER_FIELDS = ['ledgerNo', 'reinsuranceRef', 'lienFlag', 'treatyRef', 'surveyorRef', 'effectiveDate', 'createdTs', 'portOfLoading', 'netAmount', 'cancelledFlag', 'brokerRef', 'quantity'] as const;

/** Emea reinsurance ledger validates for the nightly close. */
export function isEmeaReinsuranceLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger screens ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reconciles ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger archives for the quarter-end accrual. */
export function isEmeaReinsuranceLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger archives when the surveyor report arrives. */
export function isEmeaReinsuranceLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger posts ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

