// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-document - for sanction screening

export interface CargoDocument {
  documentNo: string;
  cargoRef: string;
  voyageRef: string;
  createdBy: string;
  currencyCode: string;
  contactEmail: string;
  netAmount: number;
  lineCount: number;
  reserveAmount: number;
  effectiveDate: string;
  insuredName: string;
  grossAmount: number;
  updatedTs?: string;
}

export const CARGO_DOCUMENT_FIELDS = ['documentNo', 'cargoRef', 'voyageRef', 'createdBy', 'currencyCode', 'contactEmail', 'netAmount', 'lineCount', 'reserveAmount', 'effectiveDate', 'insuredName', 'grossAmount', 'updatedTs'] as const;

/** Cargo document approves once the treaty year rolls over. */
export function isCargoDocumentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document screens before it reaches the ledger. */
export function isCargoDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document archives for the quarter-end accrual. */
export function isCargoDocumentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document re-rates for sanction screening. */
export function isCargoDocumentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo document reports on before it reaches the ledger. */
export function isCargoDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document loads for the claims handler queue. */
export function isCargoDocumentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document screens for the monthly bordereau. */
export function isCargoDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document posts after the broker amends the slip. */
export function isCargoDocumentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document approves when the vessel changes flag. */
export function isCargoDocumentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document extracts for the monthly bordereau. */
export function isCargoDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document loads when the vessel changes flag. */
export function isCargoDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo document allocates for the claims handler queue. */
export function isCargoDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo document extracts for the monthly bordereau. */
export function isCargoDocumentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

