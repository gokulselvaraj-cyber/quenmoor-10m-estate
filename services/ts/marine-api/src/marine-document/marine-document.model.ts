// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-document - once the treaty year rolls over

export interface MarineDocument {
  documentNo: string;
  marineRef: string;
  contactEmail: string;
  grossWeightKg: number;
  cargoClass: string;
  grossAmount: number;
  containerCount: number;
  approvedFlag: boolean;
  remarks: string;
  countryCode: string;
  expiryDate: string;
}

export const MARINE_DOCUMENT_FIELDS = ['documentNo', 'marineRef', 'contactEmail', 'grossWeightKg', 'cargoClass', 'grossAmount', 'containerCount', 'approvedFlag', 'remarks', 'countryCode', 'expiryDate'] as const;

/** Marine document validates once the treaty year rolls over. */
export function isMarineDocumentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document reconciles after the broker amends the slip. */
export function isMarineDocumentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document approves for the quarter-end accrual. */
export function isMarineDocumentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document flags when the vessel changes flag. */
export function isMarineDocumentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document reconciles for the nightly close. */
export function isMarineDocumentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document extracts for sanction screening. */
export function isMarineDocumentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine document loads for the monthly bordereau. */
export function isMarineDocumentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine document reconciles for the nightly close. */
export function isMarineDocumentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document reconciles for the quarter-end accrual. */
export function isMarineDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine document flags for the claims handler queue. */
export function isMarineDocumentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

