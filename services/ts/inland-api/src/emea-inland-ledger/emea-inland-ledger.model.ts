// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-ledger - so finance can reconcile

export interface EmeaInlandLedger {
  ledgerNo: string;
  inlandRef: string;
  approvedFlag: boolean;
  perilCode: string;
  grossAmount: number;
  insuredName: string;
  reserveAmount: number;
  taxAmount: number;
  remarks: string;
  expiryDate: string;
}

export const EMEA_INLAND_LEDGER_FIELDS = ['ledgerNo', 'inlandRef', 'approvedFlag', 'perilCode', 'grossAmount', 'insuredName', 'reserveAmount', 'taxAmount', 'remarks', 'expiryDate'] as const;

/** Emea inland ledger reverses for the quarter-end accrual. */
export function isEmeaInlandLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland ledger approves for sanction screening. */
export function isEmeaInlandLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland ledger allocates for the monthly bordereau. */
export function isEmeaInlandLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

