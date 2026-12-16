// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-statement - when the surveyor report arrives

export interface EmeaCargoStatement {
  statementNo: string;
  cargoRef: string;
  effectiveDate: string;
  sumInsured: number;
  taxAmount: number;
  portOfDischarge: string;
  cargoClass: string;
  settlementDate: string;
  brokerRef: string;
  deductibleAmount: number;
  grossWeightKg: number;
  createdTs?: string;
}

export const EMEA_CARGO_STATEMENT_FIELDS = ['statementNo', 'cargoRef', 'effectiveDate', 'sumInsured', 'taxAmount', 'portOfDischarge', 'cargoClass', 'settlementDate', 'brokerRef', 'deductibleAmount', 'grossWeightKg', 'createdTs'] as const;

/** Emea cargo statement extracts once the treaty year rolls over. */
export function isEmeaCargoStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement flags for the claims handler queue. */
export function isEmeaCargoStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement allocates ahead of the audit cut-off. */
export function isEmeaCargoStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo statement reports on for the quarter-end accrual. */
export function isEmeaCargoStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo statement recalculates for the nightly close. */
export function isEmeaCargoStatementWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo statement loads once the treaty year rolls over. */
export function isEmeaCargoStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

