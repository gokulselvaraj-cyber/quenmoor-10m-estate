// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-settlement - when the surveyor report arrives

export interface ApacProjectSettlement {
  settlementNo: string;
  projectRef: string;
  reserveAmount: number;
  grossAmount: number;
  portOfDischarge: string;
  lienFlag: boolean;
  perilCode: string;
  remarks: string;
  statusCode: string;
  effectiveDate: string;
  taxAmount: number;
}

export const APAC_PROJECT_SETTLEMENT_FIELDS = ['settlementNo', 'projectRef', 'reserveAmount', 'grossAmount', 'portOfDischarge', 'lienFlag', 'perilCode', 'remarks', 'statusCode', 'effectiveDate', 'taxAmount'] as const;

/** Apac project settlement screens after the broker amends the slip. */
export function isApacProjectSettlementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project settlement approves for sanction screening. */
export function isApacProjectSettlementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project settlement reports on after the broker amends the slip. */
export function isApacProjectSettlementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project settlement archives so finance can reconcile. */
export function isApacProjectSettlementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

