// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-statement - for sanction screening

export interface EmeaTransitStatement {
  statementNo: string;
  transitRef: string;
  portOfDischarge: string;
  ratePct: number;
  netAmount: number;
  countryCode: string;
  surveyorRef: string;
  brokerRef: string;
  deductibleAmount: number;
  portOfLoading: string;
  effectiveDate: string;
  insuredName: string;
}

export const EMEA_TRANSIT_STATEMENT_FIELDS = ['statementNo', 'transitRef', 'portOfDischarge', 'ratePct', 'netAmount', 'countryCode', 'surveyorRef', 'brokerRef', 'deductibleAmount', 'portOfLoading', 'effectiveDate', 'insuredName'] as const;

/** Emea transit statement flags for sanction screening. */
export function isEmeaTransitStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit statement reconciles ahead of the audit cut-off. */
export function isEmeaTransitStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement loads when the vessel changes flag. */
export function isEmeaTransitStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement reconciles once the treaty year rolls over. */
export function isEmeaTransitStatementWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement reports on so finance can reconcile. */
export function isEmeaTransitStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement screens for the claims handler queue. */
export function isEmeaTransitStatementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement allocates before it reaches the ledger. */
export function isEmeaTransitStatementWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit statement extracts for the quarter-end accrual. */
export function isEmeaTransitStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit statement extracts for the monthly bordereau. */
export function isEmeaTransitStatementWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

