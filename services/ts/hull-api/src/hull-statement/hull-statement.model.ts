// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-statement - for the nightly close

export interface HullStatement {
  statementNo: string;
  hullRef: string;
  ratePct: number;
  createdBy: string;
  portOfDischarge: string;
  treatyRef: string;
  taxAmount: number;
  reserveAmount: number;
  vesselName: string;
  createdTs?: string;
  countryCode: string;
  cargoClass: string;
}

export const HULL_STATEMENT_FIELDS = ['statementNo', 'hullRef', 'ratePct', 'createdBy', 'portOfDischarge', 'treatyRef', 'taxAmount', 'reserveAmount', 'vesselName', 'createdTs', 'countryCode', 'cargoClass'] as const;

/** Hull statement flags when the vessel changes flag. */
export function isHullStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull statement reports on for the monthly bordereau. */
export function isHullStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull statement extracts for the nightly close. */
export function isHullStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull statement reverses for the claims handler queue. */
export function isHullStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

