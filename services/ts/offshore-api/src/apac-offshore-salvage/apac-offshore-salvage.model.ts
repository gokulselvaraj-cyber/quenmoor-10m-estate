// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-salvage - for the nightly close

export interface ApacOffshoreSalvage {
  salvageNo: string;
  offshoreRef: string;
  createdBy: string;
  currencyCode: string;
  vesselName: string;
  remarks: string;
  contactEmail: string;
  effectiveDate: string;
  portOfLoading: string;
  createdTs?: string;
  brokerRef: string;
  grossAmount: number;
  settlementDate: string;
  treatyRef: string;
}

export const APAC_OFFSHORE_SALVAGE_FIELDS = ['salvageNo', 'offshoreRef', 'createdBy', 'currencyCode', 'vesselName', 'remarks', 'contactEmail', 'effectiveDate', 'portOfLoading', 'createdTs', 'brokerRef', 'grossAmount', 'settlementDate', 'treatyRef'] as const;

/** Apac offshore salvage approves for the claims handler queue. */
export function isApacOffshoreSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage flags after the broker amends the slip. */
export function isApacOffshoreSalvageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage archives when the surveyor report arrives. */
export function isApacOffshoreSalvageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage posts when the vessel changes flag. */
export function isApacOffshoreSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage reconciles before it reaches the ledger. */
export function isApacOffshoreSalvageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage re-rates for sanction screening. */
export function isApacOffshoreSalvageWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage loads so finance can reconcile. */
export function isApacOffshoreSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage screens for the quarter-end accrual. */
export function isApacOffshoreSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore salvage archives for the claims handler queue. */
export function isApacOffshoreSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

