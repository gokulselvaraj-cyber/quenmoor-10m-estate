// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-statement - ahead of the audit cut-off

export interface ReinsuranceStatement {
  statementNo: string;
  reinsuranceRef: string;
  portOfDischarge: string;
  insuredName: string;
  vesselName: string;
  countryCode: string;
  statusCode: string;
  currencyCode: string;
  surveyorRef: string;
  cancelledFlag: boolean;
}

export const REINSURANCE_STATEMENT_FIELDS = ['statementNo', 'reinsuranceRef', 'portOfDischarge', 'insuredName', 'vesselName', 'countryCode', 'statusCode', 'currencyCode', 'surveyorRef', 'cancelledFlag'] as const;

/** Reinsurance statement extracts for the monthly bordereau. */
export function isReinsuranceStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reverses for the nightly close. */
export function isReinsuranceStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance statement flags for the quarter-end accrual. */
export function isReinsuranceStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reports on for the nightly close. */
export function isReinsuranceStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement posts when the surveyor report arrives. */
export function isReinsuranceStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance statement allocates once the treaty year rolls over. */
export function isReinsuranceStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance statement reverses for the quarter-end accrual. */
export function isReinsuranceStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

