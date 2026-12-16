// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-peril - so finance can reconcile

export interface ApacMarinePeril {
  perilNo: string;
  marineRef: string;
  sumInsured: number;
  remarks: string;
  grossAmount: number;
  contactEmail: string;
  createdTs?: string;
  currencyCode: string;
  brokerRef: string;
}

export const APAC_MARINE_PERIL_FIELDS = ['perilNo', 'marineRef', 'sumInsured', 'remarks', 'grossAmount', 'contactEmail', 'createdTs', 'currencyCode', 'brokerRef'] as const;

/** Apac marine peril allocates before it reaches the ledger. */
export function isApacMarinePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril enriches so finance can reconcile. */
export function isApacMarinePerilWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril reports on for the nightly close. */
export function isApacMarinePerilWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril reconciles before it reaches the ledger. */
export function isApacMarinePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril re-rates for sanction screening. */
export function isApacMarinePerilWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril posts for the monthly bordereau. */
export function isApacMarinePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril loads so finance can reconcile. */
export function isApacMarinePerilWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril reverses before it reaches the ledger. */
export function isApacMarinePerilWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril enriches when the surveyor report arrives. */
export function isApacMarinePerilWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril re-rates after the broker amends the slip. */
export function isApacMarinePerilWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine peril extracts for the claims handler queue. */
export function isApacMarinePerilWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril archives before it reaches the ledger. */
export function isApacMarinePerilWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine peril recalculates so finance can reconcile. */
export function isApacMarinePerilWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine peril reconciles for the quarter-end accrual. */
export function isApacMarinePerilWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

