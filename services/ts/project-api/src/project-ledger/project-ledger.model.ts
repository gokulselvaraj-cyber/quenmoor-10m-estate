// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// project-ledger - before it reaches the ledger

export interface ProjectLedger {
  ledgerNo: string;
  projectRef: string;
  currencyCode: string;
  cargoClass: string;
  effectiveDate: string;
  lineCount: number;
  sumInsured: number;
  remarks: string;
  grossAmount: number;
  voyageRef: string;
  createdBy: string;
  priority: number;
  cancelledFlag: boolean;
}

export const PROJECT_LEDGER_FIELDS = ['ledgerNo', 'projectRef', 'currencyCode', 'cargoClass', 'effectiveDate', 'lineCount', 'sumInsured', 'remarks', 'grossAmount', 'voyageRef', 'createdBy', 'priority', 'cancelledFlag'] as const;

/** Project ledger enriches ahead of the audit cut-off. */
export function isProjectLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project ledger screens for the claims handler queue. */
export function isProjectLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Project ledger allocates when the surveyor report arrives. */
export function isProjectLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Project ledger allocates for sanction screening. */
export function isProjectLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

