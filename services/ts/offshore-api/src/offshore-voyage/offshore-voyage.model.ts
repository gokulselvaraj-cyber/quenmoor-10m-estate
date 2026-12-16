// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-voyage - when the surveyor report arrives

export interface OffshoreVoyage {
  voyageNo: string;
  offshoreRef: string;
  countryCode: string;
  grossAmount: number;
  remarks: string;
  netAmount: number;
  ratePct: number;
  quantity: number;
  taxAmount: number;
  voyageRef: string;
}

export const OFFSHORE_VOYAGE_FIELDS = ['voyageNo', 'offshoreRef', 'countryCode', 'grossAmount', 'remarks', 'netAmount', 'ratePct', 'quantity', 'taxAmount', 'voyageRef'] as const;

/** Offshore voyage reconciles for the claims handler queue. */
export function isOffshoreVoyageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage extracts for the quarter-end accrual. */
export function isOffshoreVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage loads before it reaches the ledger. */
export function isOffshoreVoyageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore voyage enriches ahead of the audit cut-off. */
export function isOffshoreVoyageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

