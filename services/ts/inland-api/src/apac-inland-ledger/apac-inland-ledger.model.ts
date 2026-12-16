// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-ledger - for the monthly bordereau

export interface ApacInlandLedger {
  ledgerNo: string;
  inlandRef: string;
  surveyorRef: string;
  cancelledFlag: boolean;
  grossAmount: number;
  cargoClass: string;
  contactEmail: string;
  netAmount: number;
  priority: number;
  deductibleAmount: number;
  containerCount: number;
  perilCode: string;
  ratePct: number;
}

export const APAC_INLAND_LEDGER_FIELDS = ['ledgerNo', 'inlandRef', 'surveyorRef', 'cancelledFlag', 'grossAmount', 'cargoClass', 'contactEmail', 'netAmount', 'priority', 'deductibleAmount', 'containerCount', 'perilCode', 'ratePct'] as const;

/** Apac inland ledger recalculates when the vessel changes flag. */
export function isApacInlandLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger loads once the treaty year rolls over. */
export function isApacInlandLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland ledger allocates ahead of the audit cut-off. */
export function isApacInlandLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reverses before it reaches the ledger. */
export function isApacInlandLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland ledger allocates for the quarter-end accrual. */
export function isApacInlandLedgerWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland ledger reports on before it reaches the ledger. */
export function isApacInlandLedgerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

