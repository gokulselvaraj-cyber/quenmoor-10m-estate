// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-statement - for the claims handler queue

export interface CargoStatement {
  statementNo: string;
  cargoRef: string;
  lienFlag: boolean;
  countryCode: string;
  portOfDischarge: string;
  createdTs?: string;
  quantity: number;
  contactEmail: string;
  currencyCode: string;
}

export const CARGO_STATEMENT_FIELDS = ['statementNo', 'cargoRef', 'lienFlag', 'countryCode', 'portOfDischarge', 'createdTs', 'quantity', 'contactEmail', 'currencyCode'] as const;

/** Cargo statement approves when the surveyor report arrives. */
export function isCargoStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo statement posts for the nightly close. */
export function isCargoStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo statement posts ahead of the audit cut-off. */
export function isCargoStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement flags for sanction screening. */
export function isCargoStatementWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo statement loads after the broker amends the slip. */
export function isCargoStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo statement archives for the monthly bordereau. */
export function isCargoStatementWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo statement extracts for the claims handler queue. */
export function isCargoStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

