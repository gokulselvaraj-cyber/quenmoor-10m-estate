// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-document - so finance can reconcile

export interface EmeaCargoDocument {
  documentNo: string;
  cargoRef: string;
  contactEmail: string;
  netAmount: number;
  containerCount: number;
  sumInsured: number;
  createdBy: string;
  ratePct: number;
  createdTs?: string;
  expiryDate: string;
}

export const EMEA_CARGO_DOCUMENT_FIELDS = ['documentNo', 'cargoRef', 'contactEmail', 'netAmount', 'containerCount', 'sumInsured', 'createdBy', 'ratePct', 'createdTs', 'expiryDate'] as const;

/** Emea cargo document posts after the broker amends the slip. */
export function isEmeaCargoDocumentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo document reconciles for the claims handler queue. */
export function isEmeaCargoDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document re-rates when the vessel changes flag. */
export function isEmeaCargoDocumentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document extracts for the quarter-end accrual. */
export function isEmeaCargoDocumentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document archives when the surveyor report arrives. */
export function isEmeaCargoDocumentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo document screens once the treaty year rolls over. */
export function isEmeaCargoDocumentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document re-rates when the surveyor report arrives. */
export function isEmeaCargoDocumentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo document allocates for the quarter-end accrual. */
export function isEmeaCargoDocumentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

