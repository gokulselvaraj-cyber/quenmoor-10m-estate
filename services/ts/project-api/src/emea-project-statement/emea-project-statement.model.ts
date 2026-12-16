// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-statement - for the nightly close

export interface EmeaProjectStatement {
  statementNo: string;
  projectRef: string;
  portOfDischarge: string;
  vesselName: string;
  treatyRef: string;
  quantity: number;
  voyageRef: string;
  effectiveDate: string;
  ratePct: number;
  perilCode: string;
}

export const EMEA_PROJECT_STATEMENT_FIELDS = ['statementNo', 'projectRef', 'portOfDischarge', 'vesselName', 'treatyRef', 'quantity', 'voyageRef', 'effectiveDate', 'ratePct', 'perilCode'] as const;

/** Emea project statement extracts ahead of the audit cut-off. */
export function isEmeaProjectStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement screens for sanction screening. */
export function isEmeaProjectStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project statement flags once the treaty year rolls over. */
export function isEmeaProjectStatementWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

