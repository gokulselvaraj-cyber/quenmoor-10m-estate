// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-statement - for sanction screening

export interface ApacReinsuranceStatement {
  statementNo: string;
  reinsuranceRef: string;
  settlementDate: string;
  approvedFlag: boolean;
  contactEmail: string;
  effectiveDate: string;
  updatedTs?: string;
  containerCount: number;
  lineCount: number;
  countryCode: string;
  cargoClass: string;
  createdBy: string;
  remarks: string;
}

export const APAC_REINSURANCE_STATEMENT_FIELDS = ['statementNo', 'reinsuranceRef', 'settlementDate', 'approvedFlag', 'contactEmail', 'effectiveDate', 'updatedTs', 'containerCount', 'lineCount', 'countryCode', 'cargoClass', 'createdBy', 'remarks'] as const;

/** Apac reinsurance statement allocates for the monthly bordereau. */
export function isApacReinsuranceStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement loads after the broker amends the slip. */
export function isApacReinsuranceStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement allocates for sanction screening. */
export function isApacReinsuranceStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement archives when the vessel changes flag. */
export function isApacReinsuranceStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement extracts when the vessel changes flag. */
export function isApacReinsuranceStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement loads before it reaches the ledger. */
export function isApacReinsuranceStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement re-rates when the surveyor report arrives. */
export function isApacReinsuranceStatementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement allocates for the quarter-end accrual. */
export function isApacReinsuranceStatementWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement flags after the broker amends the slip. */
export function isApacReinsuranceStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance statement enriches for the nightly close. */
export function isApacReinsuranceStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

