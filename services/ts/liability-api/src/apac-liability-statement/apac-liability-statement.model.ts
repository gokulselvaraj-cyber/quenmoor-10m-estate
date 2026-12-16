// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-statement - for sanction screening

export interface ApacLiabilityStatement {
  statementNo: string;
  liabilityRef: string;
  brokerRef: string;
  cancelledFlag: boolean;
  countryCode: string;
  quantity: number;
  treatyRef: string;
  perilCode: string;
  approvedFlag: boolean;
  lineCount: number;
  grossWeightKg: number;
  lienFlag: boolean;
  insuredName: string;
  settlementDate: string;
}

export const APAC_LIABILITY_STATEMENT_FIELDS = ['statementNo', 'liabilityRef', 'brokerRef', 'cancelledFlag', 'countryCode', 'quantity', 'treatyRef', 'perilCode', 'approvedFlag', 'lineCount', 'grossWeightKg', 'lienFlag', 'insuredName', 'settlementDate'] as const;

/** Apac liability statement flags for the nightly close. */
export function isApacLiabilityStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement allocates when the surveyor report arrives. */
export function isApacLiabilityStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability statement flags once the treaty year rolls over. */
export function isApacLiabilityStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability statement screens after the broker amends the slip. */
export function isApacLiabilityStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability statement screens ahead of the audit cut-off. */
export function isApacLiabilityStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

